#include "pch.h"
#include "MemoryPatch.h"
#include "Diagnostics.h"
namespace Mafia::Patch {
bool same(const u8 *a,const u8 *b,u32 n) noexcept {for(u32 i=0;i<n;++i) if(a[i]!=b[i]) return 0;return 1;}

// Validate every site first, then acquire every writable page before changing any code.
// Restore page protections in reverse order, including sites on shared pages.
bool apply_all(PatchOp *ops,int count) noexcept{
 int i;DWORD temp;for(i=0;i<count;i++)if(!VirtualProtect(ops[i].dst,ops[i].n,0x40,&ops[i].old))break;
 if(i!=count){while(i>0){--i;VirtualProtect(ops[i].dst,ops[i].n,ops[i].old,&temp);}return 0;}
 for(i=0;i<count;i++)for(u32 j=0;j<ops[i].n;j++)ops[i].dst[j]=ops[i].src[j];
 for(i=0;i<count;i++)FlushInstructionCache(GetCurrentProcess(),ops[i].dst,ops[i].n);
 for(i=count-1;i>=0;i--)if(!VirtualProtect(ops[i].dst,ops[i].n,ops[i].old,&temp))Diagnostics::Log("Mafia.SetupDisplay: page protection restore warning\n");
 return 1;
}
void put32(u8 *p,u32 x) noexcept{for(int i=0;i<4;i++)p[i]=(u8)(x>>(8*i));}

}