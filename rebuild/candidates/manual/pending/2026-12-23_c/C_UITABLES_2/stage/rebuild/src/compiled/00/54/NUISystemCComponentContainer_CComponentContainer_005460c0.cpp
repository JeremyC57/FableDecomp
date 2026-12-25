// NUISystem::CComponentContainer::CComponentContainer(long defIndex) -- construct from a def index: the base constructor with it, then the class's own three vptrs
// Leaf: ??0CComponentContainer@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005460C0, 39 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity (proven): NUISystem::CComponentContainer::CComponentContainer(long defIndex); evidence: CManager::CreateComponent(long) 0x0041D21B news 0x15C bytes and constructs them with its def index; the stored vtables 0x01247AF4 / 0x01247ACC / 0x01247AC4 are CComponentContainer's (RTTI: CComponentContainer -> CChangingStateComponent -> CComponent), and the base call 0x0052CC50 stores CChangingStateComponent's vtables.
// Label: the manifest's "CComponentContainer" is propagated (family J097: five 39-byte forwarding constructors of different
//   component classes; retail has no identical-code folding).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) 0x0052CC50.
// Shape: the base constructor, then the class's three vptrs (primary +0, CObserver +4, CActionParam +0x18); the class adds
//   no members.
// Layout: retail RTTI bases CUIInterface @0, CObserver @4 (vptr, the 12-byte STLport EventsToObserve set, PreventObservation:
#define FABLE_RETAIL_CCOMPONENTCONTAINER
#define FABLE_RETAIL_CCOMPONENTCONTAINER_CTORS
#define FABLE_RETAIL_CCOMPONENTCONTAINER_OVERRIDES
#include "engine/NUISystem_CComponentContainer.h"
namespace NUISystem {
CComponentContainer::CComponentContainer(long def)
    : CChangingStateComponent(def)
{
}
}
