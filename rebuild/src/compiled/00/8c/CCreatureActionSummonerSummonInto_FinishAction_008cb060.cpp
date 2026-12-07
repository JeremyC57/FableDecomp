// CCreatureAction_SummonerSummonInto::FinishAction() -- base FinishAction, then when the summoner has a mode manager and the target is present and alive, add a new summoning mode (owner, target)
// Leaf: ?FinishAction@CCreatureAction_SummonerSummonInto@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CB060, 186 bytes (+ int3 padding), plain `ret` (virtual); vftable 0x01282E34 slot 4.
// Callees: CCombatActionBase::FinishAction 0x00859A20 (?FinishAction@CCombatActionBase@@MAEXXZ), CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CVectorMap::LowerBound 0x0040F020 (the inline GetTC of interface 0x31 = CTCCreatureModeManager), operator new 0x00BFEA1A (0x90 bytes),
//   NCreatureMode::CModeSummonerSummon ctor 0x008CC0B0 (vtable 0x01282BA0), CCountedPointer<CModeBase>(CModeBase*) 0x00718A00 (out of line,
//   built in the argument area), CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase>) 0x0073ACC0.
// Port (agent BEH41, uSI): the row-local CCombatActionBase / CBaseIntelligentPointer / class models replaced by the shared
//   engine/CCreatureAction_SummonerSummonInto.h (agent BEH40 uSS) on the landed ctor 0x008CBCF0's prelude text verbatim (so this object's
//   ??_7 / ??_G pick-any copies equal the other three rows'): PCreature (CIntelligentPointer<CThingCreatureBase> +0x08) and PTarget
//   (CIntelligentPointer<CThing> +0xA8) are the header's, the base call binds the protected PDB ?FinishAction@CCombatActionBase@@MAEXXZ.
// Mode class (agent BEH42, run uMS): the shared header engine/NCreatureMode_CModeSummonerSummon.h (new in uMS) replaces the row-local
//   declaration over CTCCreatureModeManager::CModeBase; the ctor is called by its PDB spelling ??0CModeSummonerSummon@NCreatureMode@@QAE@AAVCThing@@0@Z
//   (Ego_r 0x00903890 + FableWin 0x029F0A90; uMS respells the ctor 0x008CC0B0's self to it, TABLE_CHANGES replaces the pointer-form binder line this
//   row emitted). The arguments are the creature and target references (*PCreature.Get(), *PTarget.Get()).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO_OVERRIDES
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_SummonerSummonInto.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeSummonerSummon.h"


void CCreatureAction_SummonerSummonInto::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCCreatureModeManager* modeManager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager) && PTarget.Get() && !PTarget.Get()->IsDead())
        modeManager->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeSummonerSummon(*PCreature.Get(), *PTarget.Get())));
}
