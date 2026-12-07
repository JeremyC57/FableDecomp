// CCountedPointer<NUISystem::CComponentContainer>::ReleaseData() -- release one counted pointer
// Leaf: ?ReleaseData@?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00578A8D, 44 bytes, thiscall, `ret`. Callees: the count block's DeleteFunc (indirect), operator delete
//   0x00BFE9BC.
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is freed. Data and then
// Info are cleared.
// Name (DEF50, F49-3 / NAME_FIXES def49): FableWin.pdb ?ReleaseData@?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAEXXZ (one PDB;
//   FableWin.pdb also has the ??1 dtor spelling, so the address decides by structure).
//   Retail 0x00578E4A is `jmp 0x00578A8D`, the 5-byte ~CCountedPointer<CComponentContainer> of the NUISystem TUs, exactly the CAction pair
//   (ReleaseData 0x00429160, dtor 0x00429B72 `jmp 0x00429160`) and CComponent pair (0x004291DE / 0x00429C72); the landed callers
//   0x00571280 / 0x00570332 call this address as ReleaseData (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA). Was the PDB dtor spelling
//   ??1?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAE@XZ, which names the 0x00578E4A stub.
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete. The form of the landed
//   CAction row 0x00429160.
#pragma optimize("s",on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
namespace NUISystem { class CComponentContainer; }
template void CCountedPointer<NUISystem::CComponentContainer>::ReleaseData();
