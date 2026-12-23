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
//   engine/CObserver.h's 0x14 bytes), CActionParam @0x18 (vptr, ActionParamType). Local polymorphic partial views (the engine
//   headers for this chain are flattened data-only structs); the component bodies past the bases are not modelled.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem {
class CScrollingComponent : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CScrollingComponent();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ChangeState(unsigned long);
    virtual void UpdatePosition(float);
                           // adds no members
public:
    CScrollingComponent(long defIndex);
};

CScrollingComponent::CScrollingComponent(long defIndex)
    : CChangingStateComponent(defIndex)
{
}
}