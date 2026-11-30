// NUISystem::CMenuEntry::OnRightUnclicked() -- empty override: a menu entry does nothing when the right button is released
// Leaf: ?OnRightUnclicked@CMenuEntry@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053D140: ret (1 byte).
// Identity: NUISystem::CMenuEntry vtable 0x0124662C slot 149 (rtti-vtables-full: this address in that one slot only), the
// CClickable::OnRightUnclicked override; Ego_r.pdb / FableWin.pdb ?OnRightUnclicked@CMenuEntry@NUISystem@@UAEXXZ.
// Shape (HP31, 2026-11-30): onto engine/NUISystem_CMenuEntry.h with the HP31 override declarations (was a row-local struct).
#define FABLE_RETAIL_CMENUENTRY_HP31_DECLS
#include "engine/NUISystem_CMenuEntry.h"

void NUISystem::CMenuEntry::OnRightUnclicked()
{
}
