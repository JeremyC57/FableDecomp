// NUISystem::CMenuEntry::OnLeftClicked() -- empty override: a menu entry does nothing on a left click
// Leaf: ?OnLeftClicked@CMenuEntry@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053D130: ret (1 byte).
// Identity: NUISystem::CMenuEntry vtable 0x0124662C slot 146 (rtti-vtables-full: this address in that one slot only), the
// CClickable::OnLeftClicked override; Ego_r.pdb / FableWin.pdb ?OnLeftClicked@CMenuEntry@NUISystem@@UAEXXZ.
// Shape (HP31, 2026-11-30): onto engine/NUISystem_CMenuEntry.h with the HP31 override declarations (was a row-local struct).
#define FABLE_RETAIL_CMENUENTRY_HP31_DECLS
#include "engine/NUISystem_CMenuEntry.h"

void NUISystem::CMenuEntry::OnLeftClicked()
{
}
