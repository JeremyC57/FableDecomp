// Leaf: ?GhostGrannyHints@CV_GhostGrannyNecklaceScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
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
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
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
#include "engine/EScriptAIPriority.h"
extern CGameScriptInterfaceBase* pDSTGame;
extern CDefPointer<const CScriptDef> pGlobalScriptDef;
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600
#include "engine/fable_script_distance.h"
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& talker) const { if (PImp.IsNull()) return false; return PImp->MsgIsTalkedToBy(talker); }

void NScript::CV_GhostGrannyNecklaceScript::GhostGrannyHints()
{
    TRetVoid _Fail_Val;
    if (Game->IsObjectInThingsPossession("OBJECT_GHOST_GRANNY_NECKLACE", Game->GetHero())) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        return _Fail_Val.Return();
    }
    while (!HeroKnowsAboutNecklace) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    while (!Game->IsLevelLoaded("Greatwood_3")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    CScriptThing GettingCold = Game->GetThingWithScriptName("M_GhostGrannyGettingColder");
    CScriptThing MurderPoint = Game->GetThingWithScriptName("M_GhostGrannyMurderPoint");
    CScriptThing GrannyKilledBanditCS = Game->GetThingWithScriptName("M_GhostGrannyGiveNecklace");
    CScriptThing HeroKilledBanditCS = Game->GetThingWithScriptName("M_HeroPointForGetNecklaceCS");
    CScriptThing GhostGranny = Game->CreateCreature("CREATURE_GHOST_VILLAGER_FEMALE", GettingCold.GetPos(), "", false);
    Game->EntitySetAllStategroupsEnabled(GhostGranny, false);
    Game->EntitySetTargetable(GhostGranny, false);
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game->StartScriptingEntity(GhostGranny, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    long TriggerDistance = pGlobalScriptDef->GGN_GhostSpawnDistance;
    if (false) {} else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (BanditKilled) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            Game->RemoveThing(GhostGranny, false, true);
            GhostGranny = Game->CreateCreatureNearby("CREATURE_GHOST_VILLAGER_FEMALE", Game->GetHero().GetPos(), (float)pGlobalScriptDef->GGN_GhostSpawnNearby, "", false);
            Game->EntitySetAsDrawable(GhostGranny, false);
            Game->EntitySetAllStategroupsEnabled(GhostGranny, false);
            Game->EntitySetTargetable(GhostGranny, false);
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game->StartScriptingEntity(GhostGranny, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            }
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            {
                CScriptGameResourceObjectScriptedThingBase seh_Hero;
                while (!Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                }
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
                mymap["HERO"] = seh_Hero;
                mymap["GRAN"] = seh_me;
                CScriptGameResourceObjectMovieBase speech_movie;
                Game->StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                Game->FixMovieSequenceCamera(true);
                RunCutsceneMacro("CS_GHOSTGRANNY_NECKLACE", mymap, 0, 0, false, true);
                Game->FixMovieSequenceCamera(false);
                Game->GiveHeroObject("OBJECT_GHOST_GRANNY_NECKLACE", -1, false);
            }
            return;
        } else {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            if (IsDistanceBetweenThingsUnder(GettingCold, Game->GetHero(), (float)TriggerDistance) && !WarnedGettingCold) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                Game->CreateEffect("Ghost_Appear_01", GettingCold.GetPos(), "", 0.0f, false, false);
                Game->EntityTeleportToThing(GhostGranny, GettingCold, false);
                {
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game->StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game->GetHero(), "TEXT_QST_026_GHOST_GETTING_COLD", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game->NewScriptFrame();
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                }
                WarnedGettingCold = true;
            }
            if (IsDistanceBetweenThingsUnder(MurderPoint, Game->GetHero(), (float)TriggerDistance) && !GuidedToBanditLocation) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                CScriptThing Bandit = Game->GetThingWithScriptName("GhostGrannyBandit");
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                CScriptGameResourceObjectScriptedThingBase seh_bandit;
                Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                Game->StartScriptingEntity(Bandit, seh_bandit, SCRIPT_AI_PRIORITY_HIGHEST);
                std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
                mymap["BANDIT"] = seh_bandit;
                mymap["HERO"] = seh_hero;
                mymap["GRAN"] = seh_me;
                CScriptGameResourceObjectMovieBase speech_movie;
                Game->StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                Game->FixMovieSequenceCamera(true);
                RunCutsceneMacro("CS_GHOSTGRANNY_MURDERED", mymap, 0, 0, false, true);
                Game->FixMovieSequenceCamera(false);
                GuidedToBanditLocation = true;
            }
            if (GhostGranny.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                CScriptGameResourceObjectMovieBase speech_movie;
                Game->StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game->GetHero(), "TEXT_QST_026_GHOST_GETTING_COLD", (ETextGroupSelectionMethod)0, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                }
            }
        }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
}
