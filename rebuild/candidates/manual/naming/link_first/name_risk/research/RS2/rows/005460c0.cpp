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
//   engine/CObserver.h's 0x14 bytes), CActionParam @0x18 (vptr, ActionParamType). Local polymorphic partial views (the engine
//   headers for this chain are flattened data-only structs); the component bodies past the bases are not modelled.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
class CCharString; class CRGBColour; class CWideString;
namespace NUISystem {
class CComponentContainer : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CComponentContainer();
    virtual void Initialise();
    virtual void AddTextLine(const CWideString &, CRGBColour, unsigned long, long);
    virtual void AddTextLine(const CWideString &, CRGBColour, CCharString, long);
                           // adds no members
public:
    CComponentContainer(long defIndex);
};

CComponentContainer::CComponentContainer(long defIndex)
    : CChangingStateComponent(defIndex)
{
}
}