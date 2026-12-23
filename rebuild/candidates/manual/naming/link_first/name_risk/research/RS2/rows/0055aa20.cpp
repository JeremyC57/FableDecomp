// NUISystem::CDraggable::CDraggable(const CDraggable& other) -- copy constructor: copy the clickable base, start a fresh draggable (zero pre-drag position, not dragged, no drop action lists, snap back if dropped nowhere, no layer change) and reload its data from the def
// Leaf: ??0CDraggable@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x0055AA20, 91 bytes, thiscall `ret 4`.
// Identity (proven): stores CDraggable's three vtables 0x0124BA94 / 0x0124BA70 / 0x0124BA68 (RTTI NUISystem::CDraggable,
// direct base CClickable) after CClickable's copy constructor 0x0055B4C0; Ego_r.pdb holds exactly two CDraggable
// constructors, (long) = 0x0055A9C0 (landed, over CClickable(long) 0x0055B460) and this one.
// Callees: CClickable(const CClickable&) 0x0055B4C0, CDraggable::GetDataFromDef() 0x0055A890 (Ego_r.pdb
// ?GetDataFromDef@CDraggable@NUISystem@@QAEXXZ: called only by the two constructors, reads the def through virtual slot
// 0x1B0; reloc_bindings' RegisterDragging@CDraggable_Retail and the manifest's "SetupRumbleAction_Weak" are stand-ins).
// Shape: the base copy, the three vptrs, then the members in declaration order from one zero register:
// PositionBeforeDrag = C2DVector(0, 0) (two integer zero stores), WasDragged, the two list pointers,
// SnapBackIfDroppedNowhere = true (`mov byte ptr [esi+1A8h],1`), ChangeLayer = false, then GetDataFromDef().
// Layout: CDraggable members at Ego_r.pdb offset - 0x30: PositionBeforeDrag +0x194, WasDragged +0x19C,
// PActionsOnDropped +0x1A0, PActionsOnDroppedNowhere +0x1A4, SnapBackIfDroppedNowhere +0x1A8, ChangeLayer +0x1A9 (size 0x1AC).

#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCLICKABLE
#include "engine/NUISystem_CClickable.h"
class C2DVector; template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
template <class T> class CCountedPointer;
namespace std {
template <class _Tp> class allocator;
template <class _Tp, class _Alloc> class list;
}

namespace NUISystem {
class CAction;
class CDraggable : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDraggable();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddActionOnDropped(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnDroppedNowhere(CCountedPointer<NUISystem::CAction> &);
    virtual bool IsDragged();
    virtual void SetPositionBeforeDrag(C2DVector &);
    virtual void SetSnapBackIfDroppedNowhere(bool);
    virtual void ChangePosition(const C2DVector &, float, bool);
    virtual void OnLeftClicked();
    virtual bool IsClickable() const;
    virtual void OnLeftUnclicked();
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void UpdateMouseCursor();

public:
    C2DVector PositionBeforeDrag;                           // +0x194
    bool WasDragged;                                        // +0x19C
    std::list<CCountedPointer<CAction>, std::allocator<CCountedPointer<CAction> > >* PActionsOnDropped;          // +0x1A0
    std::list<CCountedPointer<CAction>, std::allocator<CCountedPointer<CAction> > >* PActionsOnDroppedNowhere;   // +0x1A4
    bool SnapBackIfDroppedNowhere;                          // +0x1A8
    bool ChangeLayer;                                       // +0x1A9
    CDraggable(const CDraggable& other);
    void GetDataFromDef();                                  // 0x0055A890
};

CDraggable::CDraggable(const CDraggable& other)
    : CClickable(other),
      PositionBeforeDrag(0.0f, 0.0f),
      WasDragged(false),
      PActionsOnDropped(0),
      PActionsOnDroppedNowhere(0),
      SnapBackIfDroppedNowhere(true),
      ChangeLayer(false)
{
    GetDataFromDef();
}
}