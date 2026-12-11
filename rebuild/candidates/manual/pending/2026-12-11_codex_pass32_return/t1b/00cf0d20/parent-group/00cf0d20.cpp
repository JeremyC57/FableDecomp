// Leaf: ?Main@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ
// Flags: none
// Both game PDBs place this entity and the Secret Passage mission in register_scripts.obj.
// The latter calls PhaseOne at 00DF0147. The arena parent registers the guard at 00CF0912.
#define FABLE_RETAIL_BANDIT_FORGER_TIMER_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRGBCOLOUR

#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0) { } else for
#endif
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/CSpawnedFunc2.h"
#include "engine/TRetVoid.h"


#include "engine/fable_script_animation_defaults.h"
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_FANMARKER
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE



#include "engine/CQ_ArenaHoldingScriptScript.h"
#define FABLE_RETAIL_SECRET_PASSAGE_PHASE_ONE_PASS31
#include "engine/NScript_CQ_SecretPassageScript.h"
#include "engine/CSpawnedFunc.h"

#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

#include "engine/CEntityScriptBinding.h"
void NScript::CQ_ArenaHoldingScriptScript::Main()
{
    CTimer timer;
    while (!Game.IsRegionLoaded("ArenaExterior")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_ArenaHoldingScriptScript>("EntranceGuard", this, &CEntranceGuard::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_ArenaHoldingScriptScript>("EntranceGuard2", this, &CEntranceGuard2::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_ArenaHoldingScriptScript>("OakvaleFan", this, &COakvaleFan::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_ArenaHoldingScriptScript>("BowerstoneFan", this, &CBowerstoneFan::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_ArenaHoldingScriptScript>("HookCoastFan", this, &CHookCoastFan::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_ArenaHoldingScriptScript>("FanMarker", this, &CFanMarker::Alloc, 1));
    PostAddScriptedEntities();
    Game.PostAddScriptedEntities();
    CScriptThing door = Game.GetThingWithScriptName("ArenaExtToHallOfHeroes");
    Game.SetThingAsUsable(door, false);
    Game.SetThingPersistent(door, true);
}

void NScript::CQ_SecretPassageScript::DoMission()
{
    while (!Game.IsRegionLoaded("KrakenChamber")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (!QuestStartScreenShown) {
        if (IsActiveThreadTerminating())
            return;
        Game.KickOffQuestStartScreen("Q_SecretPassage", true, false);
        QuestStartScreenShown = true;
    }
    AddSpawnedFunction(new CSpawnedFunc<CQ_SecretPassageScript>("WatchForLeaving", 0, this, &NScript::CQ_SecretPassageScript::WatchForLeaving), CCharString(""));
    AddSpawnedFunction(new CSpawnedFunc<CQ_SecretPassageScript>("BossBlockingPrisonPassage", 0, this, &NScript::CQ_SecretPassageScript::BossBlockingPrisonPassage), CCharString(""));
    Game.SetTeleportingAsActive(false);
    PhaseOne();
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (!MissionFailed)
        EndMission();
}
