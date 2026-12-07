// NUISystem::CList::GetSelectedChild() -- the selected scrolling child index
// Leaf: ?GetSelectedChild@CList@NUISystem@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CDC3, 7 bytes; CList TU (size-optimised): `mov eax,[ecx+15Ch] ; ret`. Slot 142 of ??_7CList@NUISystem@@6BCUIInterface@1@@
//   (0x012462E4; engine/NUISystem_CList.h PDB slot order, landing def27_lr evidence/MIVT.txt).
// Names: ?GetSelectedChild@CList@NUISystem@@UAEJXZ (Ego_r + FableWin name sets). Was: ?Get@T@@QAEHXZ (a row-local model); now the shared header
//   engine/NUISystem_CList.h (FABLE_RETAIL_CLIST: retail sizeof 0x1FC; members from +0x1C8 sit at retail offsets only with it).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
long CList::GetSelectedChild() { return SelectedChild; }
}
