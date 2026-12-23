// NUISystem::CScrollableList::CScrollableList(const CScrollableList& other) -- copy constructor: copy the changing-state component base, then start a fresh list (scroll timer 0, no arrow components, both arrows inactive)
// Leaf: ??0CScrollableList@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x005551D0, 71 bytes, thiscall `ret 4`.
// Identity (proven): stores CScrollableList's three vtables 0x0124A72C / 0x0124A708 / 0x0124A700 (RTTI
// NUISystem::CScrollableList, direct base CChangingStateComponent) after calling CChangingStateComponent's copy
// constructor 0x0052CCA0; Ego_r.pdb holds exactly two CScrollableList constructors, (long) and this
// ??0CScrollableList@NUISystem@@QAE@ABV01@@Z (the copy-style constructors of this hierarchy pass `other` only to the base).
// Callees: CChangingStateComponent(const CChangingStateComponent&) 0x0052CCA0.
// Shape: the base copy, then ScrollTimer / PUpArrow / PDownArrow zeroed through eax (the float shares the integer zero),
// the two arrow flags, and the three vptrs scheduled last; TopOfList / VisibleListItems / PositionOffset are left to
// Initialise.
// Layout: retail CChangingStateComponent is 0x15C bytes; CScrollableList members at Ego_r.pdb offset - 0x30: TopOfList
// +0x15C, VisibleListItems +0x160, PositionOffset +0x164, ScrollTimer +0x16C, PUpArrow +0x170, PDownArrow +0x174,
// UpArrowActive +0x178, DownArrowActive +0x179. No engine header (local polymorphic partial view).

#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem { enum EEvent; }
namespace NUISystem {
class CScrollableList : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CScrollableList();
    virtual void Initialise();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void Update(float);

public:
    unsigned long TopOfList;                                // +0x15C
    unsigned long VisibleListItems;                         // +0x160
    C2DVector PositionOffset;                               // +0x164
    float ScrollTimer;                                      // +0x16C
    CComponent* PUpArrow;                                   // +0x170
    CComponent* PDownArrow;                                 // +0x174
    bool UpArrowActive;                                     // +0x178
    bool DownArrowActive;                                   // +0x179
    CScrollableList(const CScrollableList& other);
};

CScrollableList::CScrollableList(const CScrollableList& other)
    : CChangingStateComponent(other),
      ScrollTimer(0.0f),
      PUpArrow(0),
      PDownArrow(0),
      UpArrowActive(false),
      DownArrowActive(false)
{
}
}