// NUISystem::CZoomingComponent::`scalar deleting destructor'(unsigned int flags) -- runs ~CZoomingComponent (inlined) and frees the object when bit 0 of flags is set
// Leaf: ??_GCZoomingComponent@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00546C20, 69 bytes, `ret 4`. NUISystem::CZoomingComponent vtable 0x01247DC4 slot 0
//   (RTTI); the two thunks 0x00546C00 / 0x00546C10 (vtables 0x01247DA0 / 0x01247D98) adjust `this` and jump here.
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2, CObservable slot 5 (+0x14, RemoveObserver), ~CChangingStateComponent
//   0x0052CCF0, operator delete 0x00BFE9BC.
// Shape: VC7.1 expands the user destructor ~CZoomingComponent (0x00546660) inside the
//   compiler-generated ??_G: the three vtable stores, the RemoveObserver call, the base destructor call, then
//   `test byte ptr [esp+0Ch],1` and `operator delete(this)`; `this` is returned in eax.
#define FABLE_RETAIL_CZOOMINGCOMPONENT_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CZoomingComponent.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
FABLE_FORCEINLINE CZoomingComponent::~CZoomingComponent()
{
    CManager::GetInstance()->RemoveObserver(this);
}

// Scaffolding: DestroyOne destroys one object by name, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The destructor is
// inline here and gives no strong copy.
namespace {
void DestroyOne(CZoomingComponent* component)
{
    component->CZoomingComponent::~CZoomingComponent();
}
}
}
