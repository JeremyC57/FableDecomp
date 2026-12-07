// CAIStateGroup_BanditKingCharge::Update() -- while the player is alive, run to within 4 units of it; on arrival, if it is still alive, perform
//   the BK_CHARGE_ATTACK BanditKingAttack (face target, no forced recoil) and wait; then terminate the state group
// Leaf: ?Update@CAIStateGroup_BanditKingCharge@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00961790, 234 bytes (+ int3 padding), plain `ret`; vftable slot 12 (protected virtual).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (IS_THING_ALIVE: present and not Dead), the CIntelligentPointer<const CThing> converting copy
//   (base ctor 0x00A01B10, vptr 0x01237F1C, SetPItem 0x00A01B90), CAIStateGroupBase::AIAction_MoveToThingProximity 0x0097E380 (protected, the bound
//   PDB spelling), CCharString(const char*, long) 0x0099EBF0, CCreatureAction_BanditKingAttack ctor 0x008C9410, CAIStateGroupBase::
//   AIAction_CombatPerformActionAndWait(const CCombatActionBase&, bool) 0x0097DA40, ~CCombatActionBase 0x0062E900 (the temporary's implicit dtor),
//   ~CCharString 0x0099EAE0, CAIStateGroupBase::Terminate 0x008FCF40.
// Port + respell (agent BEH41, uBK): was ?Update@CAIStateGroup_BanditKingCharge@@QAEXXZ on row-local CCreatureActionBase / CCombatActionBase /
//   CCreatureAction_BanditKingAttack / CAIBrain / CAIStateGroupBase / state-group models (the pointer ctor form and the made-up 0x0097DA40 binder
//   ?AIAction_CombatPerformActionAndWait@CAIStateGroup_BanditKingCharge@@QAEJPAVCCreatureActionBase@@_N@Z); now the PDB
//   ?Update@CAIStateGroup_BanditKingCharge@@MAEXXZ (Ego_r + FableWin; header slot 12, protected virtual) on the shared headers:
//   CAIStateGroup_BanditKingCharge.h (add-only `_UPDATE`: Player typed CIntelligentPointer<CThingPlayerCreature>, Ego_r struct_layouts),
//   CCreatureAction_BanditKingAttack.h (`_CTOR`, uBK's ctor port), CAIStateGroupBase.h (`_AIACTIONS`, `_COMBATPERFORMACTION`), the
//   landed CAIStateGroup_SummonerSummon::Update 0x0096E610 prelude (agent BEH40 uSS).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGCHARGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGCHARGE_UPDATE
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_NATURAL_TAIL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_CTOR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureAction_BanditKingAttack.h"
#include "engine/CAIStateGroup_BanditKingCharge.h"

void CAIStateGroup_BanditKingCharge::Update()
{
    bool arrived;
    if (IS_THING_ALIVE(Player)
        && AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, Player, 4.0f, arrived, AI_MOVEMENT_RUNNING, true, false, true, true, 0.0f) == AI_ACTION_FINISHED
        && IS_THING_ALIVE(Player))
    {
        CCharString anim("BK_CHARGE_ATTACK", -1);
        AIAction_CombatPerformActionAndWait(CCreatureAction_BanditKingAttack(GetCreature(), *Player, anim, true, false), false);
    }
    Terminate();
}
