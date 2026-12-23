// CCreatureAction_ScorpionCharge::CCreatureAction_ScorpionCharge(const CCreatureAction_ScorpionCharge& other) -- copy constructor: the CCombatActionBase copy, this class's vtable, then ChargeDistance, StartPos memberwise
// Leaf: ??0CCreatureAction_ScorpionCharge@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C5DC0, 75 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x01281024 whose RTTI is .?AVCCreatureAction_ScorpionCharge@@; FableWin.pdb ??0CCreatureAction_ScorpionCharge@@QAE@ABV0@@Z (donor 0x02A23490);
//   only caller the landed CCreatureAction_ScorpionCharge::Clone 0x008C5D90 (which names this callee); members are Ego_r.pdb's at retail offsets
//   (PDB - 0x18: the CCombatActionBase shrink).
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0.
// Shape (family K038, representative 0x008B8A10): the compiler's memberwise copy (written out as the init list it
//   generates): base copy constructor out of line, the vtable store, each member in declaration order (a C3DVector as
//   its three words through C3DVector's inline user copy constructor -- a trivial C3DVector copy re-bases both
//   pointers instead of using direct offsets).
#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#pragma pack(push, 1)
#include "engine/C3DVector.h"
#pragma pack(pop)
class CCreatureAction_ScorpionCharge : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsBlockable() const;
    virtual bool IsToFaceMovementDirection() const;
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual void Initialise();
    virtual bool IsToRetainSafeDistance() const;
    virtual CCreatureActionBase *Clone() const;

public:
    CCreatureAction_ScorpionCharge(const CCreatureAction_ScorpionCharge& other);
    float ChargeDistance;                     // +0x114 (PDB +300)
    C3DVector StartPos;                       // +0x118
};
CCreatureAction_ScorpionCharge::CCreatureAction_ScorpionCharge(const CCreatureAction_ScorpionCharge& other)
    : CCombatActionBase(other)
    , ChargeDistance(other.ChargeDistance)
    , StartPos(other.StartPos)
{
}
