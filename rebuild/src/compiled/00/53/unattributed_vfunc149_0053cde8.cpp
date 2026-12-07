// NUISystem::CList::SetLastInputTimeToBeNow() -- stamp the last input time with the component time
// Leaf: ?SetLastInputTimeToBeNow@CList@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CDE8, 10 bytes; CList TU (size-optimised): `mov eax,[ecx+30h] ; mov [ecx+160h],eax ; ret`. Slot 149 of ??_7CList@NUISystem@@6BCUIInterface@1@@
//   (0x012462E4; engine/NUISystem_CList.h PDB slot order, landing def27_lr evidence/MIVT.txt).
// Names: ?SetLastInputTimeToBeNow@CList@NUISystem@@UAEXXZ (Ego_r + FableWin name sets). Was: ?vfunc_149@CClass_0053cde8@@QAEXXZ (a row-local model); now the shared header
//   engine/NUISystem_CList.h (FABLE_RETAIL_CLIST: retail sizeof 0x1FC; members from +0x1C8 sit at retail offsets only with it).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
void CList::SetLastInputTimeToBeNow() { LastInputTime = Time; }
}
