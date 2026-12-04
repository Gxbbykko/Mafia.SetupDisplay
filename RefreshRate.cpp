#include "pch.h"
#include "RefreshRate.h"
#include "MemoryPatch.h"
#include "Diagnostics.h"
namespace Mafia::RefreshRate {
using Profile::u8;
using Profile::u32;
using Patch::PatchOp;
using Patch::same;
using Patch::apply_all;
using Patch::put32;
void Install(u8 *g,u8 *l){
    u8 source[]={0x8a,0x0d,0,0,0,0,0x88,0x4c,0x24,0x45};put32(source+2,(u32)(g+Profile::RefreshRateRva));
    u8 original[]={0x0f,0xb6,0x0d,0,0,0,0};put32(original+3,(u32)(l+0x1c55e5));
    u8 patch[]={0x8b,0x0d,0,0,0,0,0x90};put32(patch+2,(u32)(g+Profile::RefreshRateRva));
    u8 *at=l+0x6f2f6;
    if(!same(g+0x1bf8f6,source,10)){Diagnostics::Log("Mafia.SetupDisplay: HRR source mismatch; skipped\n");return;}
    if(same(at,patch,7))return;
    if(!same(at,original,7)){Diagnostics::Log("Mafia.SetupDisplay: HRR signature mismatch; skipped\n");return;}
    PatchOp op={at,patch,7,0};Diagnostics::Log(apply_all(&op,1)?"Mafia.SetupDisplay: HRR installed\n":"Mafia.SetupDisplay: HRR patch failed\n");
}

}