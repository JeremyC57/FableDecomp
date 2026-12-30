// 00e70460 NScript::CV_DemonDoorsScript::CDF_BeEvil::Main
// Leaf: ?Main@CDF_BeEvil@CV_DemonDoorsScript@NScript@@EAEXXZ
// Flags:
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_DEMON_DOORS_REGISTRATION_PASS29
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_WHITE_BALVERINE_GUARDS_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_ORIGINAL_COMPLETE_MEMBERS_PASS22
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
// Header binding correction: NScript expands the conversion and calls GetString at 0x00415D70.
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR

// Inline-budget: shared pause constructor expands at both dialogue sites as in the adjacent DoDamage::Main.
#define FABLE_RETAIL_BE_EVIL_MORALITY_PASS29
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
extern CDefPointer<const CScriptDef> pGlobalScriptDef;

#include "engine/CQ_SunnyvaleMasterData.h"

#include "engine/ECutsceneBehaviour.h"
#include "engine/C3DVector.h"

#include "engine/CV_DemonDoorsScript.h"

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_DemonDoorsScript::CDF_BeEvil::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    {
        CIsThingAlive predicate(Me);
        SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif

    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
            return;
        }
    }
    if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
            return;
        }
    Game.SetThingPersistent(Me, true);
    Game.EntitySetAsDamageable(Me, false);
    Game.EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    Game.EntitySetAsKillable(Me, false, false);
    CScriptThing region_exit = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
    Game.SetRegionExitAsActive(region_exit, false);
    EvilEnough = false;
    for (; true; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), (float)pGlobalScriptDef->DemonDoor_BeEvil_TriggerDistance)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        float initial_morality = Game.GetHeroMorality();
        for (; true; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            bool at_max_morality = Game.GetHeroMoralityCategory() == MORALITY_SUPER_EVIL;
            if (at_max_morality || initial_morality - Game.GetHeroMorality() >= pGlobalScriptDef->DemonDoor_BeEvil_EvilnessNeeded) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                EvilEnough = true;
            }
            if (IsDistanceBetweenThingsOver(Me, Game.GetHero(), (float)pGlobalScriptDef->DemonDoor_BeEvil_TriggerDistance))
                break;
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                if (EvilEnough) {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (!at_max_morality) {
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_OPENING", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                            }
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                    } else {
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_ALREADY_EVIL_OPENING", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                            }
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                    }
                    ParentClass.FadeOutFaceAndOpenDoor(Me, "DD_BeEvil");
                    Game.SetRegionExitAsActive(region_exit, true);
                    return;
                } else {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_INTRO", GROUP_SELECT_NONE, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                }
            }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }

}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_DemonDoorsScript::CDF_BeEvil& other) { return new NScript::CV_DemonDoorsScript::CDF_BeEvil(other); }
}
