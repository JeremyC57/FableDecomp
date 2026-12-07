// NUISystem::CList::SetNextScrollingChildAlpha(float) -- the alpha the next scrolling child gets
// Leaf: ?SetNextScrollingChildAlpha@CList@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CDF2, 13 bytes; CList TU (size-optimised): `mov eax,[esp+4] ; mov [ecx+1A0h],eax ; ret 4`. Slot 150 of ??_7CList@NUISystem@@6BCUIInterface@1@@
//   (0x012462E4; engine/NUISystem_CList.h PDB slot order, landing def27_lr evidence/MIVT.txt).
// Names: ?SetNextScrollingChildAlpha@CList@NUISystem@@UAEXM@Z (Ego_r + FableWin name sets). Was: ?Set@T@@QAEXH@Z (a row-local model); now the shared header
//   engine/NUISystem_CList.h (FABLE_RETAIL_CLIST: retail sizeof 0x1FC; members from +0x1C8 sit at retail offsets only with it).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
void CList::SetNextScrollingChildAlpha(float alpha) { NextScrollingChildAlpha = alpha; }
}
