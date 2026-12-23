// CAIStateGroup_CarryCrateAndFollow::CAIStateGroup_CarryCrateAndFollow() -- base ctor, own vtable, three CIntelligentPointer<CThing> members
// Leaf: ??0CAIStateGroup_CarryCrateAndFollow
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x00901658, 0x3F bytes. Manifest label "CAIStateGroup_IceTrollSmash_Constructor" (_global) is wrong: the vtable
// stored at +0 is 0x0128CCD8, RTTI `.?AVCAIStateGroup_CarryCrateAndFollow@@`.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10.
// Member vtable: CIntelligentPointer<CThing> 0x01238C6C for all three members (loaded once into edi).
// Layout from engine/CAIStateGroup_CarryCrateAndFollow.h: PCrate +0x14, PPreviouslyCarriedItem +0x1c,
// PThingToFollow +0x24, GotActionPoint +0x2c, ActionPointIndex +0x30, PickUpActionID +0x34 (the scalars are not
// initialised by the constructor). Local model with the real inheritance; the header flattens the bases.
// Pragma: optimize("s") -- the size TU loads a vtable constant used twice or more into a callee-saved register.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#pragma optimize("s", on)

class CThing;


#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"


struct CAIStateGroup_CarryCrateAndFollow : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();
    virtual bool IsTimingCritical() const;

    CIntelligentPointer<CThing> PCrate;                         // +0x14
    CIntelligentPointer<CThing> PPreviouslyCarriedItem;         // +0x1c
    CIntelligentPointer<CThing> PThingToFollow;                 // +0x24
    bool          GotActionPoint;                               // +0x2c
    long          ActionPointIndex;                             // +0x30
    long          PickUpActionID;                               // +0x34
    CAIStateGroup_CarryCrateAndFollow();
};

CAIStateGroup_CarryCrateAndFollow::CAIStateGroup_CarryCrateAndFollow()
    : CAIStateGroupBase()
    , PCrate()
    , PPreviouslyCarriedItem()
    , PThingToFollow()
{
}