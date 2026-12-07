// CAIStateGroup_SummonerSummon::Update() -- with a live target, perform the summon-into combat action on it and wait; then terminate.
// Leaf: ?Update@CAIStateGroup_SummonerSummon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0096E610, 101 bytes; vftable 0x0128CF80 slot 12. Callees: CBaseIntelligentPointer::GetPItem
//   0x00A01B50 (x3), CCreatureAction_SummonerSummonInto ctor 0x008CBCF0, CAIStateGroupBase::AIAction_CombatPerformActionAndWait 0x0097DA40,
//   CCombatActionBase::~CCombatActionBase 0x0062E900 (the temporary's implicit dtor), CAIStateGroupBase::Terminate 0x008FCF40.
// Port + respell (agent BEH40, uSS): was ?Update@CAIStateGroup_SummonerSummon_Methods@@QAEXXZ on a made-up `_Methods` wrapper with row-local
//   CAIStateGroupBase / CAIBrain / CCreatureActionBase / CCombatActionBase / action models, calling 0x0097DA40 through the made-up
//   ?AIAction_CombatPerformActionAndWait@CAIStateGroup_SummonerSummon_Methods@@QAEJPAVCCombatActionBase@@_N@Z (pointer to a temporary). Self
//   Ego_r.pdb 0x009931B0 + FableWin.pdb 0x02C6F650 (public virtual); the callee the PDB protected
//   ?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z (Ego_r 0x00848800 + FableWin
//   0x028923F0; landed BEH39 uCP), the action by const reference; the ctor ??0CCreatureAction_SummonerSummonInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
//   (ported in this run). Headers: CAIStateGroup_SummonerSummon.h VIRTUAL_MODEL + the add-only `_UPDATE` (typed PTarget), engine/ThingAlive.h
//   IS_THING_ALIVE, the new engine/CCreatureAction_SummonerSummonInto.h.
// Shape: IS_THING_ALIVE(PTarget) (two GetPItem calls, the dead bit +0x91), the creature read into a named local (ebx, loaded before the
//   `false` push), the 0x114-byte action temporary built in the frame from the creature and *PTarget (a third GetPItem), its implicit
//   destructor after the call; Terminate on both paths.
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
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERSUMMON_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERSUMMON_UPDATE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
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
#include "engine/CCreatureAction_SummonerSummonInto.h"
#include "engine/CAIStateGroup_SummonerSummon.h"

void CAIStateGroup_SummonerSummon::Update()
{
    if (IS_THING_ALIVE(PTarget)) {
        CThingCreatureBase& creature = GetCreature();
        AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerSummonInto(creature, *PTarget), false);
    }
    Terminate();
}
