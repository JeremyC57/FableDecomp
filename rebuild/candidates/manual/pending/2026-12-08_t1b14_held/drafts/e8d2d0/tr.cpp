#include "fable_compiler.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "engine/C3DVector.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_GhostGrannyNecklaceScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
extern CGameScriptInterfaceBase* pDSTGame;
extern CDefPointer<const CScriptDef> pGlobalScriptDef;
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600
template<> std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::map();
template<> std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::~map();
#include "engine/fable_script_distance.h"
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& talker) const { if (PImp.IsNull()) return false; return PImp->MsgIsTalkedToBy(talker); }

void NScript::CV_GhostGrannyNecklaceScript::GhostGrannyHints()
{
    TRetVoid _Fail_Val;
    if (Game->IsObjectInThingsPossession("OBJECT_GHOST_GRANNY_NECKLACE", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        return _Fail_Val.Return();
    }
    while (!HeroKnowsAboutNecklace) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    while (!Game->IsLevelLoaded("Greatwood_3")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing gettingColder = Game->GetThingWithScriptName("M_GhostGrannyGettingColder");
    CScriptThing murderPoint = Game->GetThingWithScriptName("M_GhostGrannyMurderPoint");
    CScriptThing giveNecklace = Game->GetThingWithScriptName("M_GhostGrannyGiveNecklace");
    CScriptThing heroPoint = Game->GetThingWithScriptName("M_HeroPointForGetNecklaceCS");
    CScriptThing ghost = Game->CreateCreature("CREATURE_GHOST_VILLAGER_FEMALE", gettingColder.GetPos(), "", false);
    Game->EntitySetAllStategroupsEnabled(ghost, false);
    Game->EntitySetTargetable(ghost, false);
    CScriptGameResourceObjectScriptedThingBase seh_ghost;
    if (seh_ghost.IsValid()) seh_ghost.Release();
    while (!Game->StartScriptingEntity(ghost, seh_ghost, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    long spawnDistance = pGlobalScriptDef->GGN_GhostSpawnDistance;
    if (false) {} else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (BanditKilled) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->RemoveThing(ghost, false, true);
            ghost = Game->CreateCreatureNearby("CREATURE_GHOST_VILLAGER_FEMALE", Game->GetHero().GetPos(), (float)pGlobalScriptDef->GGN_GhostSpawnNearby, "", false);
            Game->EntitySetAsDrawable(ghost, false);
            Game->EntitySetAllStategroupsEnabled(ghost, false);
            Game->EntitySetTargetable(ghost, false);
            if (seh_ghost.IsValid()) seh_ghost.Release();
            while (!Game->StartScriptingEntity(ghost, seh_ghost, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            while (!Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = seh_hero;
            cast["GRAN"] = seh_ghost;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_GHOSTGRANNY_NECKLACE", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            Game->GiveHeroObject("OBJECT_GHOST_GRANNY_NECKLACE", -1, false);
            return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (IsDistanceBetweenThingsUnder(gettingColder, Game->GetHero(), (float)spawnDistance) && !WarnedGettingCold) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->CreateEffect("Ghost_Appear_01", gettingColder.GetPos(), "", 0.0f, false, false);
            Game->EntityTeleportToThing(ghost, gettingColder, false);
            {
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                if (Game->GetHealth(seh_ghost.GetScriptThing()) > 0.0f) {
                    seh_ghost.Speak(Game->GetHero(), "TEXT_QST_026_GHOST_GETTING_COLD", (ETextGroupSelectionMethod)0, false, true, false);
                    while (seh_ghost.IsPerformingScriptTask()) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
            }
            WarnedGettingCold = true;
        }
        if (IsDistanceBetweenThingsUnder(murderPoint, Game->GetHero(), (float)spawnDistance) && !GuidedToBanditLocation) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptThing bandit = Game->GetThingWithScriptName("GhostGrannyBandit");
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_bandit;
            Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
            Game->StartScriptingEntity(bandit, seh_bandit, SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> cast;
            cast["BANDIT"] = seh_bandit;
            cast["HERO"] = seh_hero;
            cast["GRAN"] = seh_ghost;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_GHOSTGRANNY_MURDERED", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            GuidedToBanditLocation = true;
        }
        if (ghost.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            if (Game->GetHealth(seh_ghost.GetScriptThing()) > 0.0f) {
                seh_ghost.Speak(Game->GetHero(), "TEXT_QST_026_GHOST_GETTING_COLD", (ETextGroupSelectionMethod)0, false, true, false);
                while (seh_ghost.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
        }
    }
}
