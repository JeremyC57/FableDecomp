// NUISystem::CNavButton::`scalar deleting destructor'(unsigned int flags) -- run the (empty) CNavButton destructor and free the control when bit 0 is
//   set.
// Leaf: ??_GCNavButton@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00558D30, 50 bytes, thiscall, `ret 4`.
// Identity (proven): it stores CNavButton's three vtables 0x0124B04C / 0x0124B024 / 0x0124B01C (RTTI .?AVCNavButton@NUISystem@@; the CUIInterface,
//   CObserver and CActionParam sub-objects at +0, +4, +0x18) and calls NUISystem::CClickable::~CClickable 0x0055B760; it is slot 0 of the primary vtable
//   and the target of the two this-adjusting thunks just before it.
// Callees: NUISystem::CClickable::~CClickable() 0x0055B760, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CNAVBUTTON_VTABLE
#include "engine/NUISystem_CNavButton.h"
namespace NUISystem {
// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CNavButton* component)
{
    component->CNavButton::~CNavButton();
}
}
