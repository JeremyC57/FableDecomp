// NUISystem::CComponentContainer::`scalar deleting destructor'(unsigned int flags) -- run the (empty) CComponentContainer destructor and free the control when bit 0 is set
// Leaf: ??_GCComponentContainer@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005465D0, 50 bytes, thiscall, `ret 4`.
// Identity (proven): it stores CComponentContainer's three vtables 0x01247AF4 / 0x01247ACC / 0x01247AC4 (RTTI .?AVCComponentContainer@NUISystem@@; the
//   CUIInterface, CObserver and CActionParam sub-objects at +0, +4, +0x18) and calls NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0; it
//   is slot 0 of the primary vtable and the target of the two this-adjusting thunks just before it.
// Callees: NUISystem::CChangingStateComponent::~CChangingStateComponent() 0x0052CCF0, operator delete 0x00BFE9BC.
// Shape (family M125, representative 0x005465D0): the compiler-generated virtual `??_G` with CComponentContainer's empty inline destructor
//   (the three vptr stores, then the base destructor).
#define FABLE_RETAIL_CCOMPONENTCONTAINER
#define FABLE_RETAIL_CCOMPONENTCONTAINER_CTORS
#define FABLE_RETAIL_CCOMPONENTCONTAINER_OVERRIDES
#include "engine/NUISystem_CComponentContainer.h"
namespace NUISystem {
// Scaffolding: DestroyOne destroys one object by name, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The destructor is
// inline here and gives no strong copy.
namespace {
void DestroyOne(CComponentContainer* component)
{
    component->CComponentContainer::~CComponentContainer();
}
}
}
