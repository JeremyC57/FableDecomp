// NUISystem::CListArrow::CListArrow(long defIndex) -- construct from a def index: the base constructor with it, then the class's own three vptrs
// Leaf: ??0CListArrow@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054C1D0, 39 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity (proven): NUISystem::CListArrow::CListArrow(long defIndex); evidence: CManager::CreateComponent(long) 0x0041D21B constructs it with its def index; the stored vtables 0x01248F94 / 0x01248F6C / 0x01248F64 are CListArrow's (RTTI: CListArrow -> CSprite -> CChangingStateComponent -> CComponent), the base call is CSprite(long) 0x0041B800 (which stores CSprite's vtables 0x0122F5D4..).
// Label: the manifest's "CComponentContainer" is propagated (family J097: five 39-byte forwarding constructors of different
//   component classes; retail has no identical-code folding).
// Callees: NUISystem::CSprite::CSprite(long) 0x0041B800.
// Shape: the base constructor, then the class's three vptrs (primary +0, CObserver +4, CActionParam +0x18); the class adds
//   no members.
// Layout: retail RTTI bases CUIInterface @0, CObserver @4 (vptr, the 12-byte STLport EventsToObserve set, PreventObservation:
//   engine/CObserver.h's 0x14 bytes), CActionParam @0x18 (vptr, ActionParamType). Local polymorphic partial views (the engine
//   headers for this chain are flattened data-only structs); the component bodies past the bases are not modelled.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NUISystem_CSprite.h"
namespace NUISystem {
class CListArrow : public CSprite {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CListArrow();
    virtual void Initialise();
    virtual void Update(float);
    virtual void SetMinToDraw(long);
    virtual void SetMaxToDraw(long);
    virtual void ChangeState(unsigned long);
                           // adds no members
public:
    CListArrow(long defIndex);
};

CListArrow::CListArrow(long defIndex)
    : CSprite(defIndex)
{
}
}