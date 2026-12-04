#include "pch.h"
#include "LoadingScreens.h"
#include "MemoryPatch.h"
#include "Diagnostics.h"
#include "LoadingGeometry.h"
#include <intrin.h>
#pragma intrinsic(_AddressOfReturnAddress)
namespace Mafia::LoadingScreens {
using Profile::u8;
using Profile::u32;
using Patch::PatchOp;
using Patch::same;
using Patch::apply_all;
using Patch::put32;
static u8* gbase;
/* Original renderer dispatcher uses ECX=this, one callee-cleaned stack argument. */
typedef void (__thiscall *RenderFn)(u8*,u32);
typedef u32 (WINAPI *DimensionFn)(void*);
static RenderFn render_original;
static u32 loading_caller;
static int loading_first_logged;
static HorizontalGeometry snapshot(u8 *obj){
    HorizontalGeometry h={*(float*)(obj+0x14),*(float*)(obj+0x1c),*(float*)(obj+0x24)};return h;
}
static void write_geometry(u8 *obj,HorizontalGeometry h){
    *(float*)(obj+0x14)=h.x;*(float*)(obj+0x1c)=h.width;*(float*)(obj+0x24)=h.relative_x;
}
/* The observed loading root has direct leaf children. Unknown layouts fall through untouched.
 * No heap addresses, saved resolution or fixed aspect ratio are used. */
static __declspec(noinline) void __fastcall RenderLoading(u8 *root,void *unused,u32 mask){
    (void)unused;
    /* At the hooked call: [return, mask, saved EDI, saved ESI, caller return]. */
    const u32 *frame=(const u32*)_AddressOfReturnAddress();
    if(frame[4]!=loading_caller || !root || *(u32*)root!=(u32)(gbase+0x226180) || *(u32*)(root+4)!=1 || *(u32*)(root+0x2c)){
        render_original(root,mask);return;
    }
    void *renderer=*(void**)(gbase+Profile::RendererRva);
    if(!renderer){render_original(root,mask);return;}
    void **vt=*(void***)renderer;
    u32 width=((DimensionFn)vt[0x70/4])(renderer);
    u32 height=((DimensionFn)vt[0x74/4])(renderer);
    HorizontalGeometry original=snapshot(root);float scale;
    if(!height || height>65536 || !loading_scale((float)width,original.x,original.width,&scale)){
        render_original(root,mask);return;
    }
    u32 begin=*(u32*)(root+0x34),end=*(u32*)(root+0x38),capacity=*(u32*)(root+0x3c);
    if(!begin || end<begin || capacity<end || (end-begin)%4 || end-begin>64*4 || end==begin){render_original(root,mask);return;}
    u32 count=(end-begin)/4;u8 **children=(u8**)begin;
    struct {u8 *obj;HorizontalGeometry h;} saved[64];
    int canvas=0;
    for(u32 i=0;i<count;i++){
        u8 *c=children[i];if(!c || *(u32*)(c+0x2c)!=(u32)root || *(u32*)(c+0x34)!=*(u32*)(c+0x38)) {render_original(root,mask);return;}
        u32 vtable=*(u32*)c;
        if(vtable!=(u32)(gbase+0x226280)&&vtable!=(u32)(gbase+0x226500)&&vtable!=(u32)(gbase+0x226600)&&vtable!=(u32)(gbase+0x226680)){render_original(root,mask);return;}
        saved[i].obj=c;saved[i].h=snapshot(c);
        HorizontalGeometry h=saved[i].h;
        if(!(h.x>=-65536.0f && h.x<=65536.0f && h.width>=0.0f && h.width<=65536.0f && h.relative_x>=-65536.0f && h.relative_x<=65536.0f)){render_original(root,mask);return;}
        for(u32 j=0;j<i;j++)if(saved[j].obj==c){render_original(root,mask);return;}
        if(*(u32*)(c+4)==0x63 && vtable==(u32)(gbase+0x226500) && h.width-original.width>=-2.0f && h.width-original.width<=2.0f)canvas=1;
    }
    if(!canvas){render_original(root,mask);return;}
    HorizontalGeometry full={0.0f,(float)width,0.0f};write_geometry(root,full);
    for(u32 i=0;i<count;i++)write_geometry(saved[i].obj,loading_transform(saved[i].h,original.x,scale));
    if(!loading_first_logged){loading_first_logged=1;Diagnostics::Log("Mafia.SetupDisplay: loading layout expanded using live renderer width\n");}
    render_original(root,mask);
    /* Restore exact originals after normal rendering, preventing repeated scaling. */
    for(u32 i=0;i<count;i++)write_geometry(saved[i].obj,saved[i].h);
    write_geometry(root,original);
}
void Install(u8 *g){
    gbase = g;
    const u8 caller[]={0xe8,0x5b,0x6a,0,0};
    const u8 site[]={0x8b,0x4e,0x08,0x57,0xe8,0xff,0xf4,0xff,0xff};
    const u8 render[]={0x53,0x56,0x57,0x8b,0xf9,0x8b,0x47,0x08};
    if(!same(g+0x1e3d80,caller,5)||!same(g+0x1ea858,site,9)||!same(g+0x1e9d60,render,8)){
        Diagnostics::Log("Mafia.SetupDisplay: loading hook signature mismatch; skipped\n");return;
    }
    render_original=(RenderFn)(g+0x1e9d60);loading_caller=(u32)(g+0x1e3d85);
    u8 call[]={0xe8,0,0,0,0};u8 *at=g+0x1ea85c;put32(call+1,(u32)RenderLoading-((u32)at+5));
    PatchOp op={at,call,5,0};
    Diagnostics::Log(apply_all(&op,1)?"Mafia.SetupDisplay: loading hook installed\n":"Mafia.SetupDisplay: loading hook failed\n");
}

}