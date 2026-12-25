// CAIStateGroup_TavernServer::PickUpJug() -- collect the jug from the bar: free the bar point and fail when the jug
// Leaf: ?PickUpJug@CAIStateGroup_TavernServer@@QAE_NXZ
// is dead; otherwise run a CCreatureAction_PickUpJug ("COLLECT_JUG_FROM_BAR", mode 0x29) to completion with the
// creature unpushable, then free the bar point, restore pushability and report whether the action succeeded.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00967930, length 232 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PJug +0x14, three times), FreeBarPoint @ 0x00967110
// (manifest files it under CAIStateGroup_TavernKeeper; it sits among the server bodies), CAIStateGroupBase::
// SetPushableByHero(bool) @ 0x0097E330, CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0,
// CCreatureAction_PickUpThingAtTable ctor @ 0x008440C0 (owner, thing, const CCharString&, mode), the derived vtable
// 0x012963A4 (CCreatureAction_PickUpJug, rtti-vtables.tsv), CAIStateGroupBase::AIAction_PerformActionAndWait
// @ 0x0097DB70 (action, false; 2 = done), the action's pointer member dtor @ 0x00A01C10 (+0xa8) and the action base
// dtor @ 0x00693EF0 (manifest "CPhysicsMeshInfo::~CPhysicsMeshInfo" is propagated).
// Shape: the creature a named local read before the jug fetch; the action is a block-scoped local (0xb4 bytes) built by the inline derived constructor of the shared
// header; its text argument becomes a CCharString temporary (built in the one-word slot before the pushes, destroyed before the vtable
// store); the `!= 2` bool (`setne bl`) is declared outside the block so it survives the action's destructors; the
// two tails each repeat FreeBarPoint + SetPushableByHero(true); IS_THING_ALIVE tests the dead bit through an inline
// CThing::IsDead(), which gives retail's colouring (&PJug/jug in edi, creature in ebx).
// The state-group classes are a local model.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// Class (account C, 2026-12-25): the actions come from the shared headers; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_DRINK_FIXTURE_PASS27
#define FABLE_RETAIL_CCREATUREACTION_PICKUPJUG_INLINE_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_PickUpJug.h"


inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    protected: void SetPushableByHero(bool pushable);                   protected: // 0x0097E330 (NF313: IAE, both PDBs)
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool interruptible); public:   // 0x0097DB70
};

struct CAIStateGroup_TavernServer : CAIStateGroupBase {
    CIntelligentPointer<CThing> PJug;               // +0x14 CIntelligentPointer<CThingObject>
    void FreeBarPoint();                        // 0x00967110
    bool PickUpJug();
};

bool CAIStateGroup_TavernServer::PickUpJug()
{
    if (!IS_THING_ALIVE(PJug)) {
        FreeBarPoint();
        return false;
    }
    SetPushableByHero(false);
    bool failed;
    {
        CThingCreatureBase* creature = (CThingCreatureBase*)PBrain->PCreature;
        CCreatureAction_PickUpJug action(*creature, *PJug.Get());
        failed = AIAction_PerformActionAndWait(action, false) != 2;
    }
    if (failed) {
        FreeBarPoint();
        SetPushableByHero(true);
        return false;
    }
    FreeBarPoint();
    SetPushableByHero(true);
    return true;
}