#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
// Leaf: ?ProcessHostageCutscenes@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3 /d2inlS15
// FableWin 0368C0E0 and Ego_d q_banditcampbossbattle.hpp lines 414-559.
// Inline-budget: the three movie scopes expand the implicit destructor and call the counted handle release.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCRIPTED_HANDLE_ASSIGN_OWNER_PASS32
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() { }
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/CGameScriptInterfaceBase.h"

#include "engine/CWideScreenMagicPauseEntities.h"
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"

#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
#include "engine/TRetVoid.h"

void NScript::CQ_BanditCampBossBattleScript::ProcessHostageCutscenes()
{
    TRetVoid _Fail_Val;
    bool HostageDeathScenePlayed = false;
    while (!Game.IsRegionLoaded("BanditCampCentre")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing Hostage1 = Game.GetThingWithScriptName("CampHostage2");
    CScriptThing Hostage2 = Game.GetThingWithScriptName("CampHostage");
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Game.IsRegionLoaded("BanditCampCentre")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Hostage1.MsgIsKilledBy("") || Hostage2.MsgIsKilledBy("")) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                HostageKilled = true;
            }
        }
        if (HostagesRescued) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Gate3Open) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                {
                    Game.GiveHeroMorality(pGlobalScriptDef->BAC_HostageMoralityGain);
                    CScriptGameResourceObjectScriptedThingBase seh_hero;
                    CScriptGameResourceObjectScriptedThingBase seh_hostage1;
                    CScriptGameResourceObjectScriptedThingBase seh_hostage2;
                    Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game.StartScriptingEntity(Hostage1, seh_hostage1, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game.StartScriptingEntity(Hostage2, seh_hostage2, SCRIPT_AI_PRIORITY_HIGHEST);
                    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                    mymap["HERO"] = seh_hero;
                    mymap["HOST1"] = seh_hostage1;
                    mymap["HOST2"] = seh_hostage2;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    Game.FixMovieSequenceCamera(true);
                    RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN", mymap, 0, 0, false, true);
                    Game.FixMovieSequenceCamera(false);
                    Game.RemoveThing(Game.GetThingWithScriptName("Gate3Guard"), false, true);
                    Gate3Open = true;
                    return;
                }
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                {
                    Game.GiveHeroMorality(pGlobalScriptDef->BAC_HostageMoralityGain);
                    CScriptGameResourceObjectScriptedThingBase seh_hero;
                    CScriptGameResourceObjectScriptedThingBase seh_hostage1;
                    CScriptGameResourceObjectScriptedThingBase seh_hostage2;
                    Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game.StartScriptingEntity(Hostage1, seh_hostage1, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game.StartScriptingEntity(Hostage2, seh_hostage2, SCRIPT_AI_PRIORITY_HIGHEST);
                    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                    mymap["HERO"] = seh_hero;
                    mymap["HOST1"] = seh_hostage1;
                    mymap["HOST2"] = seh_hostage2;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    Game.FixMovieSequenceCamera(true);
                    RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEFREE", mymap, 0, 0, false, true);
                    Game.FixMovieSequenceCamera(false);
                    Game.RemoveThing(Game.GetThingWithScriptName("Gate3Guard"), false, true);
                    Gate3Open = true;
                    return;
                }
            }
        } else if (HostageKilled) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Hostage1.IsAlive() || Hostage2.IsAlive()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.GiveHeroMorality(pGlobalScriptDef->BAC_SingleHostageMoralityLoss);
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.GiveHeroMorality(pGlobalScriptDef->BAC_DoubleHostageMoralityLoss);
            }
            if (!Gate3Open && !HostageDeathScenePlayed) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                {
                    HostageDeathScenePlayed = true;
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        CScriptGameResourceObjectScriptedThingBase seh_hero;
                        Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                        Game.FadeScreenOut(0.5f, 0.5f, CRGBColour(0, 0, 0, 255));
                        Game.Pause(1.0f);
                        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                        RunCutsceneMacro("CS_BANDITCAMP_HOSTAGEKILL", mymap, 0, 0, false, true);
                        Game.RemoveThing(Game.GetThingWithScriptName("Gate3Guard"), false, true);
                    }
                    std::vector<CScriptThing> AllBandits;
                    Game.GetAllThingsWithScriptName("DefensiveGuardBandit", AllBandits);
                    // FableWin 0368D147 emits the same constant guard as the outer script loop.
                    if (false) {} else for (long i = 0; i < AllBandits.size(); i++) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        Game.GiveThingBestEnemyTarget(AllBandits[i], Game.GetHero());
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    CScriptThing NewLeader = Game.CreateCreature("CREATURE_BANDIT_LEADER_LEVEL2", Game.GetThingWithScriptName("DefensiveGuardLeader").GetPos(), "", false);
                    Game.GiveThingBestEnemyTarget(NewLeader, Game.GetHero());
                }
            }
            Gate3Open = true;
            return;
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
