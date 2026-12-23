// CCreatureAction_JackFloatUp::CCreatureAction_JackFloatUp(const CCreatureAction_JackFloatUp& other) -- copy constructor: the CCombatActionBase copy, this class's vtable, then FloatHeight, FloatSpeed, Moving, StartHeight memberwise
// Leaf: ??0CCreatureAction_JackFloatUp@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00977690, 75 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x01297F54 whose RTTI is .?AVCCreatureAction_JackFloatUp@@; FableWin.pdb ??0CCreatureAction_JackFloatUp@@QAE@ABV0@@Z (donor 0x02BF1EF0);
//   only caller the landed CCreatureAction_JackFloatUp::Clone 0x00977660 (which names this callee); members are Ego_r.pdb's at retail offsets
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
class CCreatureAction_JackFloatUp : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToEvadeAllHits() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;

public:
    CCreatureAction_JackFloatUp(const CCreatureAction_JackFloatUp& other);
    float FloatHeight;                        // +0x114 (PDB +300)
    float FloatSpeed;                         // +0x118
    bool Moving;                              // +0x11C
    float StartHeight;                        // +0x120
};
CCreatureAction_JackFloatUp::CCreatureAction_JackFloatUp(const CCreatureAction_JackFloatUp& other)
    : CCombatActionBase(other)
    , FloatHeight(other.FloatHeight)
    , FloatSpeed(other.FloatSpeed)
    , Moving(other.Moving)
    , StartHeight(other.StartHeight)
{
}
