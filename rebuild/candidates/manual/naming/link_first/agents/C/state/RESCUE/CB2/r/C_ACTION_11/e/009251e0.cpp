// CAIStateGroup_KrakenTentacleAttack::Update() -- perform the tentacle strike-into combat action (150) and wait for it, then terminate the group
// Leaf: ?Update@CAIStateGroup_KrakenTentacleAttack@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009251E0, length 97 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CAIStateGroupBase::AIAction_PerformActionAndWait(CCreatureActionBase*, bool) @ 0x0097DB70,
// CCombatActionBase::~CCombatActionBase @ 0x0062E900 (manifest "CTCLightningOrb::~CTCLightningOrb" is a propagated
// label), CAIStateGroupBase::Terminate @ 0x008FCF40. Vtable 0x0129044C = CCreatureAction_TentacleStrikeInto.
//
// Shape: the KrakenTentacleRise twin (0x00925170). `false` is pushed first, then the CCreatureAction_TentacleStrikeInto temporary is built inside the call: its
// inline constructor forwards (creature, 0x96, CSoundPair()) to the out-of-line base (the CSoundPair temporary is
// zeroed with immediates in its frame slot between the pushes) and stores the derived vtable after the base call
// (scheduled between the PerformActionAndWait pushes); its implicit destructor is the base destructor.
// Frame 0x120 = sound pair 8 + action 0x118 (one more dword than TentacleRise, no constructor code). No engine header for the action classes: local model.
// Naming (NF457, r454b unit with 0x009252C0): the in-class CCreatureAction_TentacleStrikeInto constructor takes `CThingCreatureBase&`, ??0CCreatureAction_TentacleStrikeInto@@QAE@AAVCThingCreatureBase@@@Z as FableWin.pdb spells it (the out-of-line row 0x009252C0); it stays inline here (retail expands it), so the object is unchanged.
// NF473 (r467b / r469c respell, unit with the ctor and ??_G of CAIStateGroup_KrakenTentacleAttack): the self is the PDB spelling
//   ?Update@CAIStateGroup_KrakenTentacleAttack@@MAEXXZ (Ego_r.pdb + FableWin.pdb name sets; protected virtual, slot 12 of the RTTI .?AVCAIStateGroup_KrakenTentacleAttack@@
//   vftable, its only retail reference), was the non-virtual ?Update@CAIStateGroup_KrakenTentacleAttack@@QAEXXZ. The base comes from the shared header
//   engine/CAIStateGroupBase.h (was a local model; same callee spellings); no engine header exists for CAIStateGroup_KrakenTentacleAttack, so the class is
//   declared as its ctor row declares it. Header debt kept (unchanged HEAD text): the local CSoundPair / CCreatureActionBase / CCombatActionBase /
//   action / CAIBrain models (retail inlines the action ctor, so the TU stores the action vftable; the full header classes are a separate port).
// Class (account C, 2026-12-25): the shared headers in place of the local copies of the action classes; the class table has retail's whole list.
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
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_CONSTRUCTORS
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TentacleStrikeInto.h"

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                  // +0x18
};

class CAIStateGroup_KrakenTentacleAttack : public CAIStateGroupBase {
public:
    CAIStateGroup_KrakenTentacleAttack();                                   // 0x008FE706
protected:
    virtual bool IsRunnable();                                                     // slot 11 0x009244D0
    virtual void Update();                                                         // slot 12 0x009251E0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_KrakenTentacleAttack) == 0x14);

void CAIStateGroup_KrakenTentacleAttack::Update()
{
    AIAction_PerformActionAndWait(CCreatureAction_TentacleStrikeInto(*PBrain->PCreature), false);
    Terminate();
}