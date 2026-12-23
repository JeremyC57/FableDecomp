// CAIStateGroup_RecoverStealableItem::CAIStateGroup_RecoverStealableItem() -- base ctor, own vtable, three intelligent pointers, NeedsCleanup = false
// Leaf: ??0CAIStateGroup_RecoverStealableItem
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x009015B9, 0x47 bytes. Manifest label "CAIStateGroup_TrollLarge_Constructor" (_global) is wrong: the vtable
// stored at +0 is 0x0128CC9C, whose RTTI type descriptor reads `.?AVCAIStateGroup_RecoverStealableItem@@`.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255 (out of line), CBaseIntelligentPointer::
// CBaseIntelligentPointer @ 0x00A01B10 (base of each inlined CIntelligentPointer<T> constructor).
// Member vtables (RTTI): CIntelligentPointer<CThing> 0x01238C6C (+0x14, +0x24, held in ebx and reused),
// CIntelligentPointer<const CThing> 0x01237F1C (+0x1c).
// Layout from engine/CAIStateGroup_RecoverStealableItem.h (PDB names): PStealableItem +0x14, PTargetPoint +0x1c,
// PPreviouslyCarriedItem +0x24, GotActionPoint +0x2c, ActionPointIndex +0x30, ReachedDestination +0x34,
// PickUpActionID +0x38, NeedsCleanup +0x3c. The header flattens the bases into bytes, so the class is modelled
// locally with the real inheritance (as the landed CAIStateGroup_GoToBed 0x008FEB6B does).
// Shape: base ctor, own vtable store (scheduled after the first member's `lea`), the three pointer members in
// declaration order, and the one initialised scalar (NeedsCleanup) last -- an init-list entry in declaration order.
// Pragma: optimize("s") -- the size TU loads a vtable constant used twice or more into a callee-saved register.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#pragma optimize("s", on)

class CThing;


#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"


struct CAIStateGroup_RecoverStealableItem : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();
    virtual bool IsTimingCritical() const;
    virtual bool IsStillValid() const;

    CIntelligentPointer<CThing>       PStealableItem;           // +0x14
    CIntelligentPointer<const CThing> PTargetPoint;             // +0x1c
    CIntelligentPointer<CThing>       PPreviouslyCarriedItem;   // +0x24
    bool          GotActionPoint;                               // +0x2c
    long          ActionPointIndex;                             // +0x30
    bool          ReachedDestination;                           // +0x34
    long          PickUpActionID;                               // +0x38
    bool          NeedsCleanup;                                 // +0x3c
    CAIStateGroup_RecoverStealableItem();
};

CAIStateGroup_RecoverStealableItem::CAIStateGroup_RecoverStealableItem()
    : CAIStateGroupBase()
    , PStealableItem()
    , PTargetPoint()
    , PPreviouslyCarriedItem()
    , NeedsCleanup(false)
{
}