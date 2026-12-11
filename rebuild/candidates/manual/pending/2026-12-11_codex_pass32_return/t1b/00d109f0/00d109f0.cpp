#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_ENDGAME_HANDLE_ASSIGN_PASS32
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
// Leaf: ?BanditKingMissionProcess@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3 /d2inlS15
// Inline-budget: S15 expands both movie cleanups and retains the three actor constructor calls in the Theresa sequence.
//
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCRIPTED_HANDLE_ASSIGN_OWNER_PASS32
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"

#include "engine/CWideScreenMagicPauseEntities.h"
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"

#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
#include "engine/EHeroAbility.h"
#include "engine/EMusicSetType.h"
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CTimer.h"
#include "engine/TRetVoid.h"
#define TE_T if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
void NScript::CQ_BanditCampBossBattleScript::BanditKingMissionProcess()
{
    TRetVoid _Fail_Val;
    while (!Game.IsLevelLoaded("BanditCampBoss")) {
        Game.NewScriptFrame();
        TE_T;
    }
    TE_T;
    Game.CancelUsingAbility(HERO_ABILITY_GHOST_SWORD_SPELL);
    Game.CancelUsingAbility(HERO_ABILITY_SUMMON_SPELL);
    Game.SetAbilityAvailability(HERO_ABILITY_GHOST_SWORD_SPELL, false);
    Game.SetAbilityAvailability(HERO_ABILITY_SUMMON_SPELL, false);
    Game.AutoSaveCheckPoint();
    Game.SetThingAsUsable(Game.GetThingWithScriptName("Gate3Inner"), false);
    Game.SetTeleportingAsActive(false);
    CScriptThing BanditKing;
    Game.OverrideMusic(MUSIC_SET_NULL, false, false);
    {
        BanditKing = Game.CreateCreature("CREATURE_BOSS_BANDIT_KING", Game.GetThingWithScriptName("BanditKingSpawn").GetPos(), "BanditKing", false);
        CScriptGameResourceObjectScriptedThingBase seh_king;
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        Game.SetAllowScreenFadingIfAlreadyFaded(true);
        RunCutsceneMacro("CS_BANDITKING_INTRO_BLACK", mymap, 0, 0, false, false);
        Game.SetAllowScreenFadingIfAlreadyFaded(false);
        mymap["HERO"] = seh_hero;
        mymap["KING"] = seh_king;
        RunCutsceneMacro("CS_BANDITKING_INTRO", mymap, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
    }
    long ScaredHealth = (Game.GetHealth(BanditKing)) / 4;
    Game.ActivateQuest("Q_BanditCamp_Barriers");
    std::vector<CScriptThing> AllWalls;
    Game.GetAllThingsWithScriptName("InvisibleWall", AllWalls);
    if (false) {} else for (long i = 0; i < AllWalls.size(); ++i) {
        TE_T;
        Game.EntitySetAsDrawable(AllWalls[i], false);
    }
    TE_T;
    Game.EntitySetAsKillable(BanditKing, false, true);
    BanditKingFightStarted = true;
    MasterScriptData.BodyGuardsMustStandAndWait = true;
    Game.OverrideMusic(MUSIC_SET_BOSS, false, false);
    {
        CScriptGameResourceObjectScriptedThingBase seh_king;
        Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
        CTimer DelayBanditKingTimer;
        DelayBanditKingTimer = 5;
        Game.EntitySetFacingAngleTowardsThing(BanditKing, Game.GetHero(), false);
        while (DelayBanditKingTimer.GetTime() > 0) {
            Game.NewScriptFrame();
            TE_T;
        }
        TE_T;
        seh_king.Release();
    }
    Game.DisplayQuestInfo(true);
    long HealthBarIndex = Game.AddQuestInfoBar(Game.GetHealth(BanditKing), 0.0f, CRGBColour(255, 0, 0, 255), CRGBColour(255, 0, 0, 255), "HUD_QUEST_ICON_TWINBLADE", "", 1.0f);
    while (Game.GetHealth(BanditKing) > ScaredHealth) {
        Game.NewScriptFrame();
        TE_T;
        Game.UpdateQuestInfoBar(HealthBarIndex, Game.GetHealth(BanditKing), -1.0f, -1.0f);
    }
    TE_T;
    Game.DeactivateQuest("Q_BanditCamp_Barriers", 0);
    Game.DisplayQuestInfo(false);
    Game.RemoveQuestInfoElement(HealthBarIndex);
    Game.StopOverrideMusic(false);
    Game.ModifyThingHealth(BanditKing, ScaredHealth - Game.GetHealth(BanditKing), false);
    if (BanditKing.IsAlive()) {
        TE_T;
        BanditKingFightEnded = true;
        MasterScriptData.BodyGuardsMustStandAndWait = false;
        CScriptThing Sister = Game.CreateCreature("CREATURE_SISTER", Game.GetThingWithScriptName("BanditKingSpawn").GetPos(), "HeroSister", false);
        {
            BanditsNeededForCutscene = true;
            CScriptGameResourceObjectScriptedThingBase seh_king;
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_sister;
            Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(Sister, seh_sister, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["KING"] = seh_king;
            mymap["HERO"] = seh_hero;
            mymap["SISTER"] = seh_sister;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_BANDITKING_THERESA", mymap, 0, 0, false, true);
            Game.PlayAVIMovie("Data\\Video\\3_theresa_flashback_comp.xmv");
            TheresaFrescoShown = true;
            mymap["KING"] = seh_king;
            mymap["HERO"] = seh_hero;
            mymap["SISTER"] = seh_sister;
            RunCutsceneMacro("CS_BANDITKING_THERESA_END", mymap, 0, 0, false, true);
            Game.FixMovieSequenceCamera(false);
            Game.RemoveThing(Game.GetNearestWithScriptName(Game.GetThingWithScriptName("Gate3Inner"), "CROWDBANDITS"), false, true);
            Game.RemoveThing(Game.GetNearestWithScriptName(Game.GetThingWithScriptName("Gate3Inner"), "CROWDBANDITS"), false, true);
            Game.ResetPlayerCreatureCombatMultiplier();
            Game.GiveHeroExperience(pGlobalScriptDef->BAC_TheresaExperienceGift);
            BanditsNeededForCutscene = false;
        }
        ItsAllOver = true;
    }
    Game.Pause(0.2f);
    Game.FadeScreenIn();
    Game.OpenDoor(Game.GetThingWithScriptName("Gate3Inner"));
    Game.SetAbilityAvailability(HERO_ABILITY_GHOST_SWORD_SPELL, true);
    Game.SetAbilityAvailability(HERO_ABILITY_SUMMON_SPELL, true);
    while (!Game.IsLevelLoaded("BanditCampResidential")) {
        Game.NewScriptFrame();
        TE_T;
    }
    TE_T;
    if (TwinBladeKilled) {
        TE_T;
        Game.GiveHeroRenownPoints(pGlobalScriptDef->BAC_RenownAward);
        Game.GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeKilledMorality);
    } else {
        TE_T;
        Game.GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeSavedMorality);
    }
    Game.SetTeleportingAsActive(true);
    MissionSucceeded = true;
}
