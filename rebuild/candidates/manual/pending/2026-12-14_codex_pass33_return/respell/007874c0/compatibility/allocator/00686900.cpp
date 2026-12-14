// CTCBase::OnLevelUnload -- the base thing component does nothing when its level unloads
// Leaf: ?OnLevelUnload@CTCBase@@UAEXXZ
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n43, R520-2 port_onto_header): defined on the real class of engine/CTCBase.h
//   (FABLE_RETAIL_CTCBASE: slot 15, `// 15 0x00686900`, the Ego_r.pdb / FableWin.pdb spelling), in the form of the landed 0x006868B0.
//   Was ?OnLevelUnload@CTCBase@@QAEXXZ (a local empty class).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#include "engine/CCountedPointer.h"
void CTCBase::OnLevelUnload()
{
}
