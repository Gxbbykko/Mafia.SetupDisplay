#include "pch.h"
#include "DisplayModes.h"
#include "MemoryPatch.h"
#include "Diagnostics.h"
namespace Mafia::DisplayModes {
using Profile::u8;
using Profile::u32;
using Patch::PatchOp;
using Patch::same;
using Patch::apply_all;
using Patch::put32;
static u8 *gbase, *lsbase;
static u8 current_mode(void){return gbase[Profile::DisplayModeRva];}
// Mode 4 matches upstream zero-metric behavior; mode 2 remains unchanged.
static int WINAPI ModeMetrics(int index){
    if(current_mode()==4)return 0;
    if(current_mode()==2&&(index==4||index==7||index==8||index==15))return 0;
    if(current_mode()==1){typedef int (WINAPI *Fn)(int);Fn old=*(Fn*)(lsbase+0x9b1c8);return old(index);}
    return GetSystemMetrics(index);
}
static HWND WINAPI ModeCreateWindow(DWORD ex,LPCSTR cls,LPCSTR title,DWORD style,int x,int y,int w,int h,HWND parent,HMENU menu,HINSTANCE instance,LPVOID param){
    if(current_mode()==4){
        /* Match upstream frame removal and post-creation centering, preserving
         * the requested window size. Include the monitor origin for nonzero
         * desktop coordinates and fall back safely if the monitor query fails. */
        HWND window=CreateWindowExA(ex,cls,title,style&0xff30ffffu,x,y,w,h,parent,menu,instance,param);
        if(window && style!=0x50000000u && !parent && w>0 && h>0){
            MONITORINFO mi{};mi.cbSize=sizeof(mi);
            HMONITOR mon=MonitorFromWindow(GetDesktopWindow(),MONITOR_DEFAULTTONEAREST);
            if(mon && GetMonitorInfoW(mon,&mi)){
                int mw=mi.rcMonitor.right-mi.rcMonitor.left,mh=mi.rcMonitor.bottom-mi.rcMonitor.top;
                if(mw>0 && mh>0)SetWindowPos(window,0,mi.rcMonitor.left+(mw-w)/2,mi.rcMonitor.top+(mh-h)/2,w,h,0x14);
            }else{
                int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1);
                if(sw>0 && sh>0)SetWindowPos(window,0,(sw-w)/2,(sh-h)/2,w,h,0x14);
            }
        }
        Diagnostics::Log("Mafia.SetupDisplay: borderless windowed requested\n");
        return window;
    }
    if(current_mode()==2 && !(style&0x40000000u)){
        style &= 0xff30ffffu; // remove native overlapped frame, as FusionFix does
        int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1);
        if(w>0&&h>0&&sw>0&&sh>0){x=(sw-w)/2;y=(sh-h)/2;}
        Diagnostics::Log("Mafia.SetupDisplay: borderless window requested; desktop refresh rate applies\n");
    }
    return CreateWindowExA(ex,cls,title,style,x,y,w,h,parent,menu,instance,param);
}

void Install(u8 *g,u8 *l){
    gbase = g; lsbase = l;
    const u8 sig[]={0xf6,0xda,0x1b,0xd2,0x83,0xe2,0x02};
    u8 *site=g+0x1bf8c2;
    u8 readMode[]={0x8a,0x15,0,0,0,0};put32(readMode+2,(u32)(g+Profile::DisplayModeRva));
    if(!same(g+0x1bf8ae,readMode,6)||!same(site,sig,sizeof(sig))){Diagnostics::Log("Mafia.SetupDisplay: Game mode signature mismatch; skipped\n");return;}
    u8 metricSig[]={0x8b,0x35,0,0,0,0},createSig[]={0x8b,0x35,0,0,0,0};
    put32(metricSig+2,(u32)(l+0x9b1c8));put32(createSig+2,(u32)(l+0x9b1d0));
    const u32 metricSites[]={0x6e8a5,0x71f13,0x72010};
    for(int i=0;i<3;i++)if(!same(l+metricSites[i],metricSig,6)){Diagnostics::Log("Mafia.SetupDisplay: metric signature mismatch; skipped\n");return;}
    if(!same(l+0x6e9e0,createSig,6)){Diagnostics::Log("Mafia.SetupDisplay: window signature mismatch; skipped\n");return;}
    u8 metricPatch[]={0xbe,0,0,0,0,0x90},createPatch[]={0xbe,0,0,0,0,0x90};
    put32(metricPatch+1,(u32)ModeMetrics);put32(createPatch+1,(u32)ModeCreateWindow);
    // SHR DL,1: carry is bit 0, so modes 0,2,4 are windowed; 1 is exclusive.
    const u8 modePatch[]={0xd0,0xea};
    PatchOp ops[5];int n=0;
    for(int i=0;i<3;i++)ops[n++]=PatchOp{l+metricSites[i],metricPatch,6,0};
    ops[n++]=PatchOp{l+0x6e9e0,createPatch,6,0};ops[n++]=PatchOp{site,modePatch,2,0};
    Diagnostics::Log(apply_all(ops,n)?"Mafia.SetupDisplay: modes installed\n":"Mafia.SetupDisplay: mode patch failed\n");
}

}