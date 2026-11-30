// NUISystem::CFrontEndButton::OnRightUnclicked() -- empty override: a front-end button does nothing when the right button is released
// Leaf: ?OnRightUnclicked@CFrontEndButton@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054DB40: ret (1 byte).
// Identity: NUISystem::CFrontEndButton vtable 0x01249554 slot 149 (rtti-vtables-full: this address in that one slot only), the
// CClickable::OnRightUnclicked override; Ego_r.pdb / FableWin.pdb ?OnRightUnclicked@CFrontEndButton@NUISystem@@MAEXXZ (protected).
// Shape (HP31, 2026-11-30): onto engine/NUISystem_CFrontEndButton.h with the HP31 override declaration (was a row-local struct).
#define FABLE_RETAIL_CFRONTENDBUTTON_HP31_DECLS
#include "engine/NUISystem_CFrontEndButton.h"

void NUISystem::CFrontEndButton::OnRightUnclicked()
{
}
