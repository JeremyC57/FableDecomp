// NUISystem::CList::GetScrollBarOutside() -- the outside scroll bar component
// Leaf: ?GetScrollBarOutside@CList@NUISystem@@UAEPAVCComponent@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CE66, 7 bytes; CList TU (size-optimised): `mov eax,[ecx+1DCh] ; ret`. Slot 176 of ??_7CList@NUISystem@@6BCUIInterface@1@@
//   (0x012462E4; engine/NUISystem_CList.h PDB slot order, landing def27_lr evidence/MIVT.txt).
// Names: ?GetScrollBarOutside@CList@NUISystem@@UAEPAVCComponent@2@XZ (Ego_r + FableWin name sets). Was: ?Get@T@@QAEHXZ (a row-local model); now the shared header
//   engine/NUISystem_CList.h (FABLE_RETAIL_CLIST: retail sizeof 0x1FC; members from +0x1C8 sit at retail offsets only with it).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
CComponent* CList::GetScrollBarOutside() { return PScrollBarOutside; }
}
