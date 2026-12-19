// NUISystem::CNavButton::CNavButton(long) -- CClickable(owner) then the three vtables of the component chain
// Leaf: ??0CNavButton@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558B90, length 39 bytes (+ int3 padding).
// Callees: NUISystem::CClickable::CClickable(long) @ 0x0055B460. Vtables 0x0124B04C / 0x0124B024 / 0x0124B01C = NUISystem::CNavButton
//   (rtti-vtables.tsv; RTTI bases CUIInterface @0, CObserver @4, CActionParam @0x18). The class adds no members of its own: the body is
//   the base constructor and the three vtable stores.
// Header port (MC3_NAVBUTTON_1): the local partial models were replaced by the shared engine/NUISystem_CNavButton.h chain with the opt-in
//   FABLE_RETAIL_CNAVBUTTON_VTABLE (the inline empty virtual destructor, Ego_r ??1CNavButton@NUISystem@@UAE@XZ, and the ChangeState override
//   0x00558C70). This translation unit stores the vptrs, so VC7.1 emits the three vftables here with the class's ??_G (0x00558D30, byte-identical
//   to the landed row's copy) and the two this-adjusting ??_E thunks 0x00558D10 (+4) and 0x00558D20 (+0x18), which are Option S thin rows of
//   this file. Hand vftable check: 150 + 8 + 1 slots against retail; every slot names the retail address's function except three landed
//   placeholder spellings of the CClickable overrides (slots 141 OnDeactivate 0x0055AF30, 144 OnUnhovered 0x0055AEF0, 149 OnRightUnclicked
//   0x0055AD30; NAME_FIXES.tsv).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CNAVBUTTON_VTABLE
#include "engine/NUISystem_CNavButton.h"
NUISystem::CNavButton::CNavButton(long owner)
    : CClickable(owner)
{
}
