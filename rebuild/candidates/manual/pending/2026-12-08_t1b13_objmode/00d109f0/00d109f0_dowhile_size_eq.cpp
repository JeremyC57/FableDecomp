//
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0, called inside the expanded movie dtor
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
#define TD do { if (IsActiveThreadTerminating()) return; } while (0)
#define TE_T if (IsActiveThreadTerminating()) return
void NScript::CQ_BanditCampBossBattleScript::BanditKingMissionProcess()
{
    while (!Game->IsLevelLoaded("BanditCampBoss")) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    Game->CancelUsingAbility(HERO_ABILITY_GHOST_SWORD_SPELL);
    Game->CancelUsingAbility(HERO_ABILITY_SUMMON_SPELL);
    Game->SetAbilityAvailability(HERO_ABILITY_GHOST_SWORD_SPELL, false);
    Game->SetAbilityAvailability(HERO_ABILITY_SUMMON_SPELL, false);
    Game->AutoSaveCheckPoint();
    Game->SetThingAsUsable(Game->GetThingWithScriptName("Gate3Inner"), false);
    Game->SetTeleportingAsActive(false);
    CScriptThing king;
    Game->OverrideMusic(MUSIC_SET_NULL, false, false);
    king = Game->CreateCreature("CREATURE_BOSS_BANDIT_KING", Game->GetThingWithScriptName("BanditKingSpawn").GetPos(), "BanditKing", false);
    {
        CScriptGameResourceObjectScriptedThingBase seh_king;
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game->StartScriptingEntity(king, seh_king, (EScriptAIPriority)4);
        Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        do{
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        Game->FixMovieSequenceCamera(true);
        Game->SetAllowScreenFadingIfAlreadyFaded(true);
        RunCutsceneMacro("CS_BANDITKING_INTRO_BLACK", mymap, 0, 0, false, false);
        Game->SetAllowScreenFadingIfAlreadyFaded(false);
        mymap["HERO"] = seh_hero;
        mymap["KING"] = seh_king;
        RunCutsceneMacro("CS_BANDITKING_INTRO", mymap, 0, 0, false, true);
        Game->FixMovieSequenceCamera(false);
        }while(0);
    }
    long king_health = Game->GetHealth(king) * 0.25f;
    Game->ActivateQuest("Q_BanditCamp_Barriers");
    std::vector<CScriptThing> walls;
    Game->GetAllThingsWithScriptName("InvisibleWall", walls);
    if (false) {} else for (unsigned long i = 0; i < walls.size(); i++) {
        TE_T;
        Game->EntitySetAsDrawable(walls[i], false);
    }
    TE_T;
    Game->EntitySetAsKillable(king, false, true);
    BanditKingFightStarted = true;
    MasterScriptData->BodyGuardsMustStandAndWait = true;
    Game->OverrideMusic(MUSIC_SET_BOSS, false, false);
    {
        CScriptGameResourceObjectScriptedThingBase seh_king;
        Game->StartScriptingEntity(king, seh_king, (EScriptAIPriority)4);
        CTimer timer;
        timer = 5;
        Game->EntitySetFacingAngleTowardsThing(king, Game->GetHero(), false);
        while (timer.GetTime() > 0) {
            Game->NewScriptFrame();
            TE_T;
        }
        TE_T;
        seh_king.Release();
    }
    Game->DisplayQuestInfo(true);
    long bar = Game->AddQuestInfoBar(Game->GetHealth(king), 0.0f, CRGBColour(255, 0, 0, 255), CRGBColour(255, 0, 0, 255), "HUD_QUEST_ICON_TWINBLADE", "", 1.0f);
    while (Game->GetHealth(king) > king_health) {
        Game->NewScriptFrame();
        TE_T;
        Game->UpdateQuestInfoBar(bar, Game->GetHealth(king), -1.0f, -1.0f);
    }
    TE_T;
    Game->DeactivateQuest("Q_BanditCamp_Barriers", 0);
    Game->DisplayQuestInfo(false);
    Game->RemoveQuestInfoElement(bar);
    Game->StopOverrideMusic(false);
    Game->ModifyThingHealth(king, king_health - Game->GetHealth(king), false);
    if (king.IsAlive()) {
        TE_T;
        BanditKingFightEnded = true;
        MasterScriptData->BodyGuardsMustStandAndWait = false;
        CScriptThing sister = Game->CreateCreature("CREATURE_SISTER", Game->GetThingWithScriptName("BanditKingSpawn").GetPos(), "HeroSister", false);
        BanditsNeededForCutscene = true;
        {
            CScriptGameResourceObjectScriptedThingBase seh_king;
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_sister;
            Game->StartScriptingEntity(king, seh_king, (EScriptAIPriority)4);
            Game->StartScriptingEntity(sister, seh_sister, (EScriptAIPriority)4);
            Game->StartScriptingEntity(Game->GetHero(), seh_hero, (EScriptAIPriority)4);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["KING"] = seh_king;
            mymap["HERO"] = seh_hero;
            mymap["SISTER"] = seh_sister;
            do{
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_BANDITKING_THERESA", mymap, 0, 0, false, true);
            Game->PlayAVIMovie("Data\\Video\\3_theresa_flashback_comp.xmv");
            TheresaFrescoShown = true;
            mymap["KING"] = seh_king;
            mymap["HERO"] = seh_hero;
            mymap["SISTER"] = seh_sister;
            RunCutsceneMacro("CS_BANDITKING_THERESA_END", mymap, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            Game->RemoveThing(Game->GetNearestWithScriptName(Game->GetThingWithScriptName("Gate3Inner"), "CROWDBANDITS"), false, true);
            Game->RemoveThing(Game->GetNearestWithScriptName(Game->GetThingWithScriptName("Gate3Inner"), "CROWDBANDITS"), false, true);
            Game->ResetPlayerCreatureCombatMultiplier();
            Game->GiveHeroExperience(pGlobalScriptDef->BAC_TheresaExperienceGift);
            BanditsNeededForCutscene = false;
            }while(0);
        }
        ItsAllOver = true;
    }
    Game->Pause(0.2f);
    Game->FadeScreenIn();
    Game->OpenDoor(Game->GetThingWithScriptName("Gate3Inner"));
    Game->SetAbilityAvailability(HERO_ABILITY_GHOST_SWORD_SPELL, true);
    Game->SetAbilityAvailability(HERO_ABILITY_SUMMON_SPELL, true);
    while (!Game->IsLevelLoaded("BanditCampResidential")) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    if (TwinBladeKilled) {
        TE_T;
        Game->GiveHeroRenownPoints(pGlobalScriptDef->BAC_RenownAward);
        Game->GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeKilledMorality);
    } else {
        TE_T;
        Game->GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeSavedMorality);
    }
    Game->SetTeleportingAsActive(true);
    MissionSucceeded = true;
}
