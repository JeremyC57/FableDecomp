// NUISystem::CScrollingComponent::CScrollingComponent(long defIndex) -- construct from a def index: the base constructor with it, then the class's own three vptrs
// Leaf: ??0CScrollingComponent@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00546F40, 39 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity (proven): NUISystem::CScrollingComponent::CScrollingComponent(long defIndex); evidence: CManager::CreateComponent(long) 0x0041D21B constructs it with its def index; the stored vtables 0x012482CC / 0x012482A8 / 0x012482A0 are CScrollingComponent's (RTTI: CScrollingComponent -> CChangingStateComponent -> CComponent), the base call is CChangingStateComponent(long) 0x0052CC50.
// Label: the manifest's "CComponentContainer" is propagated (family J097: five 39-byte forwarding constructors of different
//   component classes; retail has no identical-code folding).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) 0x0052CC50.
// Shape: the base constructor, then the class's three vptrs (primary +0, CObserver +4, CActionParam +0x18); the class adds
//   no members.
// Layout: retail RTTI bases CUIInterface @0, CObserver @4 (vptr, the 12-byte STLport EventsToObserve set, PreventObservation:
#define FABLE_RETAIL_CSCROLLINGCOMPONENT_OVERRIDES
#include "engine/NUISystem_CScrollingComponent.h"
namespace NUISystem {
// its own body is nowhere in Fable.exe: the deleting destructor 0x00547260 expands it
inline CScrollingComponent::~CScrollingComponent()
{
}

CScrollingComponent::CScrollingComponent(long def)
    : CChangingStateComponent(def)
{
}
}
