#ifndef FABLE_ENGINE_CQ_BANDITCAMPBOSSBATTLESCRIPT_H
#define FABLE_ENGINE_CQ_BANDITCAMPBOSSBATTLESCRIPT_H
// Retail opt-in (chunk 783): NScript::CQ_BanditCampBossBattleScript, new header (no includer before chunk 783).
// Layout: Ego_r.pdb CQ_BanditCampBossBattleScript (struct_layouts_egor.tsv, 132 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48): the flags +0x48..+0x54, KingHealth +0x58, flags +0x5c..+0x65, AngryBanditNeeded +0x68,
// BanditsNeededForCutscene +0x6c, PubGameChatted +0x6d -- the offsets the landed rows read (Init 0x00D03610 writes the flags,
// CCampHostage2::Main 0x00D08790 reads HostagesRescued +0x4e / HostageKilled +0x4f, CGate3Guard::Main 0x00D07490 reads
// Gate3Open +0x4d). Retail methods: ctor 0x00D035E0, Init 0x00D03610, RegisterMain 0x00D03820, WatchForTermination 0x00D04260.
// Nested entity script: only CGate3Guard so far (Ego_r.pdb CGate3Guard, 28 bytes: CEntityScriptBase 0x14, ParentClass +0x14,
// PMasterData +0x18; vtable 0x012C8E9C: 1 Main 0x00D07490, 2 Init 0x00D07410, 3 GetParentScript 0x00D073E0; Alloc 0x00D07340).
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData>, as the Sunnyvale quest scripts (the master-data type reaches no mangled name
// used here). ParentClass is a reference as in the other quest headers (engine/CV_DemonDoorsScript.h, CQ_ArenaScript.h).
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_BanditCampBossBattleScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
// Opt-in (AUTH30 / AUTH30B, rows 0x00D05A60 / 0x00D06130 Main, 0x00D05910 / 0x00D05FE0 Alloc; advisor decision 2026-11-27 R1 / R2):
// CAssassin2 / CAssassin3 ::Main, ::Alloc and the (parent, data, me) ctor defined in the class.
// Inferred: in-class placement. Ego_d.pdb line records put both Main bodies in q_banditcampbossbattle.hpp (file id 4944, lines
//   997-1037 and 1053-1092; FableWin.pdb agrees), after the one-line boilerplate (Alloc + ctor + GetParentScript, line 987 / 1043)
//   and Init (990-994 / 1046-1050). FableWin.pdb module register_scripts.obj S_FRAMEPROC flags Main, Alloc, the ctor, GetParentScript
//   and Init "marked inline"; register_scripts.cpp's own LoadDataFromMarker / ConsolePlayCutscene / RegisterScripts are not (control).
//   No PDB on disk has LF_UDT_SRC_LINE records, so the class head line is not read from a type record.
// The registered objects also emit GetParentScript at 0x00D059B0 / 0x00D06080. The Init definitions remain external.
// Needs FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS and FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS (Game references, as both
// original PDBs have them). The bodies need these types.
#if !defined(FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS) || !defined(FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS)
#error FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30 needs the original CLevelScriptBase / CEntityScriptBase members
#endif
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CIsThingAlive.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#endif
namespace NScript {
class CQ_SunnyvaleMasterData;
#if defined(FABLE_RETAIL_BANDIT_KING_ACTOR_PASS33) && defined(FABLE_RETAIL_BANDIT_KING_MISSION_PASS33)
// Fidelity: local scaffolding. These helpers describe the lifetime and inline
// boundaries of the actor handles. Neither name is a recovered game symbol.
struct BanditIntroActor {
    CScriptGameResourceObjectScriptedThingBase handle;
    FABLE_FORCEINLINE BanditIntroActor() {}
    FABLE_FORCEINLINE ~BanditIntroActor();
};

// Inline-budget: retail calls the complete scripted handle destructor twice.
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
FABLE_FORCEINLINE BanditIntroActor::~BanditIntroActor() {}
#ifdef _MSC_VER
#pragma inline_depth()
#endif

template<class Script>
FABLE_FORCEINLINE void CreateBanditKing(Script& script, CScriptThing& BanditKing)
{
    BanditKing = script.Game.CreateCreature("CREATURE_BOSS_BANDIT_KING",
        script.Game.GetThingWithScriptName("BanditKingSpawn").GetPos(), "BanditKing", false);
}
#endif
class CQ_BanditCampBossBattleScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_GATE2_GUARD_CTORS_PASS31
    CQ_BanditCampBossBattleScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
#if defined(FABLE_RETAIL_ASSASSIN2_PARENT_DECL_PASS29) && !defined(FABLE_RETAIL_GATE2_GUARD_CTORS_PASS31)
    // Opt-in (P50PRED unit assassins): the CAssassin2 / CAssassin3 Main tests build the parent script; the GATE2 declaration above.
    CQ_BanditCampBossBattleScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void RegisterMain();                                         // 0x00D03820
    virtual void Main();
    virtual void Init();                                                 // 0x00D03610
    void WatchForTermination();                                          // 0x00D04260
    // Retail opt-in (chunk 787): the spawned thread bodies Main 0x00D038E0 hands to CSpawnedFunc (thread-name literals + Ego_r.pdb
    //   ?<Name>@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ), and the nested entity scripts its bindings allocate (Ego_r.pdb
    //   ?Alloc@<Class>@CQ_BanditCampBossBattleScript@NScript@@SI...); declarations only, no layout change.
#if defined(FABLE_RETAIL_BANDIT_KING_ACTOR_PASS33) && defined(FABLE_RETAIL_BANDIT_KING_MISSION_PASS33)
    // Inferred: FableWin module 23 marks this member inline.
    void BanditKingMissionProcess()
    {
        // Inline-budget: depth zero retains the retail calls for temporary
        // actors, map construction and outer cleanup on cancellation.
        TRetVoid _Fail_Val;
        while (!Game.IsLevelLoaded("BanditCampBoss")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        Game.CancelUsingAbility(HERO_ABILITY_GHOST_SWORD_SPELL);
        Game.CancelUsingAbility(HERO_ABILITY_SUMMON_SPELL);
        Game.SetAbilityAvailability(HERO_ABILITY_GHOST_SWORD_SPELL, false);
        Game.SetAbilityAvailability(HERO_ABILITY_SUMMON_SPELL, false);
        Game.AutoSaveCheckPoint();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        Game.SetThingAsUsable(Game.GetThingWithScriptName("Gate3Inner"), false);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.SetTeleportingAsActive(false);
        CScriptThing BanditKing;
        Game.OverrideMusic(MUSIC_SET_NULL, false, false);
        {
            CreateBanditKing(*this, BanditKing);
            BanditIntroActor seh_king;
            BanditIntroActor seh_hero;
            Game.StartScriptingEntity(BanditKing, seh_king.handle, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(Game.GetHero(), seh_hero.handle, SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["HERO"] = seh_hero.handle;
            // Fidelity: a local wrapper preserves the counted release at scope exit.
            struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
            Game.StartMovieSequence("", speech.movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.FixMovieSequenceCamera(true);
            Game.SetAllowScreenFadingIfAlreadyFaded(true);
            RunCutsceneMacro("CS_BANDITKING_INTRO_BLACK", mymap, 0, 0, false, false);
            Game.SetAllowScreenFadingIfAlreadyFaded(false);
            mymap["HERO"] = seh_hero.handle;
            mymap["KING"] = seh_king.handle;
            RunCutsceneMacro("CS_BANDITKING_INTRO", mymap, 0, 0, false, true);
            Game.FixMovieSequenceCamera(false);
        }
        long ScaredHealth = (Game.GetHealth(BanditKing)) / 4;
        Game.ActivateQuest("Q_BanditCamp_Barriers");
        std::vector<CScriptThing> AllWalls;
        Game.GetAllThingsWithScriptName("InvisibleWall", AllWalls);
        if (false) {} else for (long i = 0; i < AllWalls.size(); ++i) {
            if (IsActiveThreadTerminating()) {
                _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
            Game.EntitySetAsDrawable(AllWalls[i], false);
        }
        if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        Game.EntitySetAsKillable(BanditKing, false, true);
        BanditKingFightStarted = true;
        GetMasterData()->BodyGuardsMustStandAndWait = true;
        Game.OverrideMusic(MUSIC_SET_BOSS, false, false);
        {
            CScriptGameResourceObjectScriptedThingBase seh_king;
            Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
            {
                CTimer DelayBanditKingTimer;
                DelayBanditKingTimer = 5;
                Game.EntitySetFacingAngleTowardsThing(BanditKing, Game.GetHero(), false);
                while (DelayBanditKingTimer.GetTime() > 0) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); goto cancelDuringDelay; }
                }
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); goto cancelAfterDelay; }
                seh_king.Release();
            }
            // Keep the two cancellation paths separate. The timer is already
            // gone here. Only a normal exit calls seh_king.Release().
            goto delayComplete;
        cancelDuringDelay:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        cancelAfterDelay:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        delayComplete:
            ;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.DisplayQuestInfo(true);
        long HealthBarIndex = Game.AddQuestInfoBar(Game.GetHealth(BanditKing), 0.0f, CRGBColour(255, 0, 0), CRGBColour(255, 0, 0), "HUD_QUEST_ICON_TWINBLADE", "", 1.0f);
        while (Game.GetHealth(BanditKing) > ScaredHealth) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) {
                _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
            Game.UpdateQuestInfoBar(HealthBarIndex, Game.GetHealth(BanditKing), -1.0f, -1.0f);
        }
        if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        Game.DeactivateQuest("Q_BanditCamp_Barriers", 0);
        Game.DisplayQuestInfo(false);
        Game.RemoveQuestInfoElement(HealthBarIndex);
        Game.StopOverrideMusic(false);
        Game.ModifyThingHealth(BanditKing, ScaredHealth - Game.GetHealth(BanditKing), false);
        if (BanditKing.IsAlive()) {
            if (IsActiveThreadTerminating()) {
                _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
            BanditKingFightEnded = true;
            GetMasterData()->BodyGuardsMustStandAndWait = false;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            CScriptThing Sister = Game.CreateCreature("CREATURE_SISTER", Game.GetThingWithScriptName("BanditKingSpawn").GetPos(), "HeroSister", false);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            {
                BanditsNeededForCutscene = true;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                CScriptGameResourceObjectScriptedThingBase seh_king;
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                CScriptGameResourceObjectScriptedThingBase seh_sister;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
                Game.StartScriptingEntity(Sister, seh_sister, SCRIPT_AI_PRIORITY_HIGHEST);
                Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                mymap["KING"] = seh_king;
                mymap["HERO"] = seh_hero;
                mymap["SISTER"] = seh_sister;
                {
                    struct SpeechMovie { CScriptGameResourceObjectMovieBase movie; } speech;
                    Game.StartMovieSequence("", speech.movie);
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
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    Game.RemoveThing(Game.GetNearestWithScriptName(Game.GetThingWithScriptName("Gate3Inner"), "CROWDBANDITS"), false, true);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    Game.RemoveThing(Game.GetNearestWithScriptName(Game.GetThingWithScriptName("Gate3Inner"), "CROWDBANDITS"), false, true);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    Game.ResetPlayerCreatureCombatMultiplier();
                    Game.GiveHeroExperience(pGlobalScriptDef->BAC_TheresaExperienceGift);
                    BanditsNeededForCutscene = false;
                }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            ItsAllOver = true;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.Pause(0.2f);
        Game.FadeScreenIn();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        Game.OpenDoor(Game.GetThingWithScriptName("Gate3Inner"));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.SetAbilityAvailability(HERO_ABILITY_GHOST_SWORD_SPELL, true);
        Game.SetAbilityAvailability(HERO_ABILITY_SUMMON_SPELL, true);
        while (!Game.IsLevelLoaded("BanditCampResidential")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) {
                _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
        }
        if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        if (TwinBladeKilled) {
            if (IsActiveThreadTerminating()) {
                _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
            Game.GiveHeroRenownPoints(pGlobalScriptDef->BAC_RenownAward);
            Game.GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeKilledMorality);
        } else {
            if (IsActiveThreadTerminating()) {
                _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
            Game.GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeSavedMorality);
        }
        Game.SetTeleportingAsActive(true);
        MissionSucceeded = true;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
#elif defined(FABLE_RETAIL_BANDIT_KING_MISSION_PASS33)
    // Inferred: FableWin module 23 marks this member inline.
    void BanditKingMissionProcess()
    {
        TRetVoid _Fail_Val;
        while (!Game.IsLevelLoaded("BanditCampBoss")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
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
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            Game.EntitySetAsDrawable(AllWalls[i], false);
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        Game.EntitySetAsKillable(BanditKing, false, true);
        BanditKingFightStarted = true;
        GetMasterData()->BodyGuardsMustStandAndWait = true;
        Game.OverrideMusic(MUSIC_SET_BOSS, false, false);
        {
            CScriptGameResourceObjectScriptedThingBase seh_king;
            Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
            CTimer DelayBanditKingTimer;
            DelayBanditKingTimer = 5;
            Game.EntitySetFacingAngleTowardsThing(BanditKing, Game.GetHero(), false);
            while (DelayBanditKingTimer.GetTime() > 0) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            }
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            seh_king.Release();
        }
        Game.DisplayQuestInfo(true);
        long HealthBarIndex = Game.AddQuestInfoBar(Game.GetHealth(BanditKing), 0.0f, CRGBColour(255, 0, 0), CRGBColour(255, 0, 0), "HUD_QUEST_ICON_TWINBLADE", "", 1.0f);
        while (Game.GetHealth(BanditKing) > ScaredHealth) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            Game.UpdateQuestInfoBar(HealthBarIndex, Game.GetHealth(BanditKing), -1.0f, -1.0f);
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        Game.DeactivateQuest("Q_BanditCamp_Barriers", 0);
        Game.DisplayQuestInfo(false);
        Game.RemoveQuestInfoElement(HealthBarIndex);
        Game.StopOverrideMusic(false);
        Game.ModifyThingHealth(BanditKing, ScaredHealth - Game.GetHealth(BanditKing), false);
        if (BanditKing.IsAlive()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            BanditKingFightEnded = true;
            GetMasterData()->BodyGuardsMustStandAndWait = false;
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
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (TwinBladeKilled) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            Game.GiveHeroRenownPoints(pGlobalScriptDef->BAC_RenownAward);
            Game.GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeKilledMorality);
        } else {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            Game.GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeSavedMorality);
        }
        Game.SetTeleportingAsActive(true);
        MissionSucceeded = true;
    }
#else
    void BanditKingMissionProcess();                                     // 0x00D109F0
#endif
    void WatchForBanditCampGates();                                      // 0x00D04770
    void ProcessHostageCutscenes();                                      // 0x00D0FE80
    void CheckForFirstAreaMassacre();                                    // 0x00D0EE70
    void CheckForSecondAreaMassacre();                                   // 0x00D0F640
    void CheckForSecondAreaDoorHelp();                                   // 0x00D043A0
    class CGate2Guard1;                                                  // Alloc 0x00D071F0
    class CBCGameMaster;                                                 // Alloc 0x00D066B0
    class CAssassinMarker;                                               // Alloc 0x00D048C0
    class CAssassin1;                                                    // Alloc 0x00D04990
    class CAssassin2;                                                    // Alloc 0x00D05910
    class CAssassin3;                                                    // Alloc 0x00D05FE0
    class CCampHostage;                                                  // Alloc 0x00D07D20
    class CCampHostage2;                                                 // Alloc 0x00D08670
    class CCampHostageDoor;                                              // Alloc 0x00D08A70
    class CCampHostageGuard;                                             // Alloc 0x00D08E50
    class CBanditForger;                                                 // Alloc 0x00D0C2C0
    class CBanditKing;                                                   // Alloc 0x00D0A700
    class CCROWDBANDITS;                                                 // Alloc 0x00D0B2D0
    bool AttackedOuterGateGuards;                                        // +0x48
    bool AttackedGate2OuterGuard;                                        // +0x49
    bool AttackedGate3OuterGuard;                                        // +0x4a
    bool Gate1Open;                                                      // +0x4b
    bool Gate2Open;                                                      // +0x4c
    bool Gate3Open;                                                      // +0x4d
    bool HostagesRescued;                                                // +0x4e
    bool HostageKilled;                                                  // +0x4f
    bool ItsAllOver;                                                     // +0x50
    bool TheresaFrescoShown;                                             // +0x51
    bool BanditKingFightStarted;                                         // +0x52
    bool BanditKingFightEnded;                                           // +0x53
    bool BanditKingCrowdSpawn;                                           // +0x54
    long KingHealth;                                                     // +0x58 (PDB int)
    bool SpokenToSecondGuard;                                            // +0x5c
    bool MissionSucceeded;                                               // +0x5d
    bool MissionFailed;                                                  // +0x5e
    bool Gate1Passed;                                                    // +0x5f
    bool AssassinsUnderAttack;                                           // +0x60
    bool AssassinCutsceneTriggered;                                      // +0x61
    bool TalkedToAssassin;                                               // +0x62
    bool PlayGuardTooCloseCutscene;                                      // +0x63
    bool TwinBladeKilled;                                                // +0x64
    bool TwinBladeAttacked;                                              // +0x65
    long AngryBanditNeeded;                                              // +0x68
    bool BanditsNeededForCutscene;                                       // +0x6c
    bool PubGameChatted;                                                 // +0x6d
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_GATE2GUARD1
    // Retail opt-in (Codex pass 21): both original PDBs, size 0x20; native
    // Alloc 00D071F0 and vtable 012C8E80 prove Main slot 1, Init slot 2.
#ifdef FABLE_RETAIL_BANDIT_CAMP_OPEN_GATE_PASS31
    void OpenGate(float delay, CCharString gate)
    {
        Game.Pause(delay);
        Game.OpenDoor(Game.GetThingWithScriptName(gate));
    }
#else
    void OpenGate(float, CCharString); // 00D0EBC0, both PDB signatures and thread target.
#endif
    class CGate2Guard1 : public CEntityScriptBase {
    public:
        typedef CQ_BanditCampBossBattleScript TParentClass;
#ifdef FABLE_RETAIL_GATE_ORIGINAL_FACTORY_PASS31
        CGate2Guard1(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        { return CCountedPointer<CEntityScriptBase>(new CGate2Guard1(parent, data, me)); }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
#ifdef FABLE_RETAIL_GATE_ORIGINAL_BODY_PASS31
        // Inferred: the FableWin CGate2Guard1 Main is marked inline in register_scripts.obj.
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.EntitySetAsKillable(Me, false, true);
            CTimer MoanTimer;
            MoanTimer = 0;
            bool TalkedTo = false;
            long HitNumber = 0;
            for (;; Game.NewScriptFrame()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (!ParentClass.Gate2Open) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        switch (HitNumber) {
                        case 0:
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_HIT_FIRST", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Me.SetFriendsWithEverythingFlag(true);
                            ++HitNumber;
                            break;
                        case 1:
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_HIT_SECOND", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Me.SetFriendsWithEverythingFlag(true);
                            break;
                        case 2:
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_HIT_THIRD", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Me.SetFriendsWithEverythingFlag(true);
                            break;
                        case 3:
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_HIT_FOURTH", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            Me.SetFriendsWithEverythingFlag(false);
                            Game.ModifyThingHealth(Me, 10000.0f, false);
                            Game.EntitySetAsKillable(Me, true, true);
                            Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                            Game.ClearThingHasInformation(Me);
                            break;
                        }
                    }
                    if (MoanTimer.GetTime() <= 0 && IsDistanceBetweenThingsUnder(Game.GetHero(), Me, 8.0f)) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        long Conversation = Game.AddNewConversation(Me, false, false);
                        Game.AddPersonToConversation(Conversation, Game.GetHero());
                        if (!TalkedTo) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            TalkedTo = true;
                            Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT2_COMMENT_FIRST", false, Me, Game.GetHero());
                        } else {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT2_COMMENT_SECOND", false, Me, Game.GetHero());
                        }
                        MoanTimer = 10;
                    }
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        ParentClass.SpokenToSecondGuard = true;
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        if (!Game.IsObjectInThingsPossession("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS", Game.GetHero())) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            CScriptGameResourceObjectMovieBase speech_movie;
                            Game.StartMovieSequence("", speech_movie);
                            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_GATE_BLOCKED", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                        } else {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_MEDIUM);
                            {
                                CScriptGameResourceObjectMovieBase speech_movie;
                                Game.StartMovieSequence("", speech_movie);
                                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                    seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_GIVEN_CAMP_PASS", GROUP_SELECT_NONE, false, true, false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating())
                                            return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                            }
                            ParentClass.Gate2Open = true;
                            ParentClass.AddSpawnedFunction(new CSpawnedFunc2<CQ_BanditCampBossBattleScript, float, CCharString>(
                                CCharString("ParentClass.", -1) + CCharString("OpenGate", -1), 0, &ParentClass,
                                &CQ_BanditCampBossBattleScript::OpenGate, 2.0f, "Gate2Outer"), CCharString(""));
                            long HLStyleConversationIndex = Game.AddNewConversation(Me, false, false);
                            Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                            Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_009_BANDIT2_PASS", false, Me, Game.GetHero());
                            Game.ClearThingHasInformation(Me);
                        }
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                } else {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_ASIDE", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                    }
                    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        {
                            CScriptGameResourceObjectMovieBase speech_movie;
                            Game.StartMovieSequence("", speech_movie);
                            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT2_ATTACKED_NEW", GROUP_SELECT_NONE, false, true, false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                        }
                        Me.SetFriendsWithEverythingFlag(false);
                        Game.EntitySetAsKillable(Me, true, true);
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        Game.ClearThingHasInformation(Me);
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (true) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
#else
        virtual void Main();
#endif
        virtual void Init();
    protected:
        CQ_BanditCampBossBattleScript& ParentClass; // +0x14
        CQ_SunnyvaleMasterData* PMasterData; // +0x18
    private:
        long AIState; // +0x1c
    };
#endif
    class CGate3Guard : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_BANDIT_GATE_THREE_FACTORY_PASS31
        CGate3Guard(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        { return CCountedPointer<CEntityScriptBase>(new CGate3Guard(parent, data, me)); }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D07340
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D073E0
    private:
#ifdef FABLE_RETAIL_BANDIT_GATE_THREE_BODY_PASS31
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            bool TalkedTo = false;
            bool SpokenToMe = false;
            CTimer MoanTimer;
            MoanTimer = 0;
            Game.SetQuestCardObjective("Q_BanditCamp", "TEXT_QUEST_BANDIT_CAMP_OBJECTIVE_06", "", "BanditCampMain");
            // Inferred: the generated frame loop has an outer constant-true guard.
            if (true) {
                for (;; Game.NewScriptFrame()) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                        || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                            && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        if (seh_me.IsValid())
                            seh_me.Release();
                        Game.ClearThingHasInformation(Me);
                        while (true) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                        // Inferred: the debug script generator retains this termination check after the idle loop.
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (!ParentClass.Gate3Open) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (MoanTimer.GetTime() <= 0 && IsDistanceBetweenThingsUnder(Game.GetHero(), Me, 8.0f)) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            long Conversation = Game.AddNewConversation(Me, false, false);
                            Game.AddPersonToConversation(Conversation, Game.GetHero());
                            if (!SpokenToMe) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                SpokenToMe = true;
                                Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT3_COMMENT_FIRST", false, Me, Game.GetHero());
                            } else {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Game.AddLineToConversation(Conversation, "TEXT_QST_009_BANDIT3_COMMENT_SECOND", false, Me, Game.GetHero());
                            }
                            MoanTimer = 10;
                        }
                        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (!TalkedTo) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                if (seh_me.IsValid())
                                    seh_me.Release();
                                while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                {
                                    CScriptGameResourceObjectMovieBase speech_movie;
                                    Game.StartMovieSequence("", speech_movie);
                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                        seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT3_COMMENT_FIRST_CHAT", GROUP_SELECT_NONE, false, true, false);
                                        while (seh_me.IsPerformingScriptTask()) {
                                            Game.NewScriptFrame();
                                            if (IsActiveThreadTerminating())
                                                return _Fail_Val.Return();
                                        }
                                        if (IsActiveThreadTerminating())
                                            return _Fail_Val.Return();
                                    }
                                    TalkedTo = true;
                                }
                            } else {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                if (seh_me.IsValid())
                                    seh_me.Release();
                                while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating())
                                        return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                {
                                    CScriptGameResourceObjectMovieBase speech_movie;
                                    Game.StartMovieSequence("", speech_movie);
                                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                                        seh_me.Speak(Game.GetHero(), "TEXT_QST_009_BANDIT3_COMMENT_SECOND_CHAT", GROUP_SELECT_NONE, false, true, false);
                                        while (seh_me.IsPerformingScriptTask()) {
                                            Game.NewScriptFrame();
                                            if (IsActiveThreadTerminating())
                                                return _Fail_Val.Return();
                                        }
                                        if (IsActiveThreadTerminating())
                                            return _Fail_Val.Return();
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
#else
        virtual void Main();                                             // slot 1 0x00D07490
#endif
        virtual void Init();                                             // slot 2 0x00D07410
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSINS_PASS29
    class CAssassin2 : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
        CAssassin2(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent)
        {
            PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
        }
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        {
            return CCountedPointer<CEntityScriptBase>(new CAssassin2(parent, data, me));
        }
#else
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_TYPED_CTORS_PASS29
        CAssassin2(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);
#endif
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
        // FableWin marks the getter inline in register_scripts.obj. The 4-byte leaf returns the parent reference at +0x14.
        virtual CScriptBase* GetParentScript() const { return &ParentClass; }
#else
        virtual CScriptBase* GetParentScript() const;
#endif
    private:
// FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_MAIN_DECL_ONLY: for the units of Alloc and GetParentScript, which reach Main through the class table only.
#if defined(FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30) && !defined(FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_MAIN_DECL_ONLY)
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            bool TalkedTo = false;
            while (!ParentClass.AssassinsUnderAttack && !ParentClass.AssassinCutsceneTriggered) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                    || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                        && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    ParentClass.AssassinsUnderAttack = true;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (!TalkedTo) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_ASSASSIN2_INTRO", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        TalkedTo = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_ASSASSIN2_REPEAT", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                    }
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (ParentClass.AssassinCutsceneTriggered) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                seh_me.Release();
            }
            Game.ClearThingHasInformation(Me);
        }
#else
        virtual void Main();
#endif
        virtual void Init();
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CAssassin3 : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
        CAssassin3(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent)
        {
            PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
        }
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        {
            return CCountedPointer<CEntityScriptBase>(new CAssassin3(parent, data, me));
        }
#else
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_TYPED_CTORS_PASS29
        CAssassin3(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);
#endif
#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
        // FableWin marks the getter inline in register_scripts.obj. The 4-byte leaf returns the parent reference at +0x14.
        virtual CScriptBase* GetParentScript() const { return &ParentClass; }
#else
        virtual CScriptBase* GetParentScript() const;
#endif
    private:
// FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_MAIN_DECL_ONLY: for the units of Alloc and GetParentScript, which reach Main through the class table only.
#if defined(FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30) && !defined(FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_MAIN_DECL_ONLY)
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            bool TalkedTo = false;
            while (!ParentClass.AssassinsUnderAttack && !ParentClass.AssassinCutsceneTriggered) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                    || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                        && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    ParentClass.AssassinsUnderAttack = true;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (!TalkedTo) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_ASSASSIN3_INTRO", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        TalkedTo = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_ASSASSIN3_REPEAT", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                    }
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (ParentClass.AssassinCutsceneTriggered) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                seh_me.Release();
            }
            Game.ClearThingHasInformation(Me);
        }
#else
        virtual void Main();
#endif
        virtual void Init();
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_ASSASSIN1
    // Retail opt-in (chunk 845, re-applied by B24A11 2026-11-24 onto today's header): Ego_r.pdb CAssassin1 (28 bytes: CEntityScriptBase
    //   0x14, ParentClass +0x14, PMasterData +0x18); vtable 0x012C8B9C: 0 scalar deleting dtor 0x00D04A40, 1 Main 0x00D04AE0, 2 Init
    //   0x00D04A60, 3 GetParentScript 0x00D04A30, 4-6 the CEntityScriptBase OnPersist / OnPredicateFail / OnInterrupted (0x00CDEBC0..
    //   0x00CDEBE0); Alloc 0x00D04990. Names: Ego_r.pdb / FableWin.pdb ?Main@ / ?Init@ / ?GetParentScript@ / ?Alloc@CAssassin1@
    //   CQ_BanditCampBossBattleScript@NScript@@ (FableWin 0x03691C40 / 0x03691B40 / 0x03691B20 / 0x03691A10). Declarations only; existing
    //   includers do not define the macro.
    class CAssassin1 : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D04990
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D04A30
    private:
        virtual void Main();                                             // slot 1 0x00D04AE0
        virtual void Init();                                             // slot 2 0x00D04A60
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_ASSASSINMARKER
    // Retail opt-in (chunk 863, re-applied by B24A4 2026-11-24 onto today's header): Ego_r.pdb CAssassinMarker (28 bytes:
    //   CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18; the landed Alloc 0x00D048C0 allocates 0x1c); vtable 0x012C8B80:
    //   0 scalar deleting dtor 0x00D04970, 1 Main 0x00D11930, 2 CEntityScriptBase::Init 0x00CDEBB0 (not overridden), 3 GetParentScript
    //   0x00D04960, 4 OnPersist 0x00CDEBC0, 5 OnPredicateFail 0x00CDEBD0, 6 OnInterrupted 0x00CDEBE0 (base). Names: Ego_r.pdb /
    //   FableWin.pdb ?Main@CAssassinMarker@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ. Declarations only; existing includers do not
    //   define the macro.
    class CAssassinMarker : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D048C0
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D04960
    private:
        virtual void Main();                                             // slot 1 0x00D11930
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_BANDITKING
    // Retail opt-in (chunk 800): Ego_r.pdb CBanditKing (32 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18,
    //   HealthBarIndex +0x1c -- Main 0x00D0A830 stores AddQuestInfoBar's result at [esi+1Ch]); vtable 0x012C9474: 0 scalar deleting
    //   dtor 0x00D0A810, 1 Main 0x00D0A830, 2 CEntityScriptBase::Init 0x00CDEBB0 (not overridden), 3 GetParentScript 0x00D0A7A0,
    //   4 CEntityScriptBase::OnPersist 0x00CDEBC0, 5 OnPredicateFail 0x00D0A7B0, 6 CEntityScriptBase::OnInterrupted 0x00CDEBE0;
    //   Alloc 0x00D0A700 (the landed rows' leaves). Declarations only; existing includers do not define the macro.
    class CBanditKing : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D0A700
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D0A7A0
    private:
        virtual void Main();                                             // slot 1 0x00D0A830
        virtual void OnPredicateFail();                                  // slot 5 0x00D0A7B0
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    private:
        long HealthBarIndex;                                             // +0x1c
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS
    // Retail opt-in (p25A, 0x00D0B3E0): Ego_r.pdb CCROWDBANDITS (28 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData
    //   +0x18); vtable 0x012C95F0 (read from retail .rdata): 0 scalar deleting dtor 0x00D0B3C0, 1 Main 0x00D0B3E0, 2 CEntityScriptBase::Init
    //   0x00CDEBB0 (not overridden), 3 GetParentScript 0x00D0B370, 4 CEntityScriptBase::OnPersist 0x00CDEBC0, 5 OnPredicateFail
    //   0x00D0B380; Alloc 0x00D0B2D0 (bound by the landed script Main 0x00D038E0, "CROWDBANDITS"). Ego_r.pdb names Alloc / Main /
    //   OnPredicateFail. Declarations only; existing includers do not define the macro.
    class CCROWDBANDITS : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D0B2D0
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS_CTOR
        // NF186 opt-in (q4862, ??_G 0x00D0B3C0): the PDB ctor
        //   ??0CCROWDBANDITS@CQ_BanditCampBossBattleScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (Ego_r.pdb / FableWin.pdb;
        //   no retail address: Alloc 0x00D0B2D0 expands it). Declaration only.
        CCROWDBANDITS(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me);
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D0B370
    private:
        virtual void Main();                                             // slot 1 0x00D0B3E0
        virtual void OnPredicateFail();                                  // slot 5 0x00D0B380
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE
    // Retail opt-in (chunk 852): Ego_r.pdb CCampHostage (28 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18);
    //   vtable 0x012C8F8C: 0 scalar deleting dtor 0x00D07E30, 1 Main 0x00D07E50, 2 Init 0x00D07DD0, 3 GetParentScript 0x00D07DC0,
    //   4..6 the CEntityScriptBase defaults 0x00CDEBC0 / 0x00CDEBD0 / 0x00CDEBE0; Alloc 0x00D07D20. Names: Ego_r.pdb / FableWin.pdb
    //   ?<Name>@CCampHostage@CQ_BanditCampBossBattleScript@NScript@@ (Main / Init private EAEXXZ). Declarations only.
    class CCampHostage : public CEntityScriptBase {
    public:
#if defined(FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_INLINE) || defined(FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_FACTORY)   // FACTORY: ctor + Alloc alone (for the Alloc row 0x00D07D20)
        CCampHostage(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing)
          : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) {
            return CCountedPointer<CEntityScriptBase>(new CCampHostage(parent,data,thing));
        }   // 0x00D07D20
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D07D20
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D07DC0
    private:
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_INLINE
        // Retail opt-in (B12A 2026-12-08, row 0x00D07E50): Main in class: FableWin.pdb register_scripts.obj line table puts
        //   CCampHostage::Main at q_banditcampbossbattle.hpp lines 1437+ (0002:01F0CED0), i.e. the body is in the header (EXTRA_RULES
        //   2026-11-27 R1; the CCampHostageGuard / CBanditForger form). Locals HelpTimer / HelpLevel / Conversation: FableWin.pdb S_BPREL32.
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CTimer HelpTimer;
            HelpTimer = 0;
            long HelpLevel = 0;
            while (!ParentClass.HostagesRescued && !ParentClass.HostageKilled) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (HelpTimer.GetTime() <= 0 && IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 8.0f)) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
                    long Conversation = Game.AddNewConversation(Me, false, false);
                    Game.AddPersonToConversation(Conversation, Game.GetHero());
                    seh_me.PlayAnimation("CS_SHOUT_FOR_HELP", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
                    switch (HelpLevel) {
                    case 0:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_SHOUT_FIRST", false, Me, Game.GetHero());
                        HelpLevel = 1;
                        break;
                    case 1:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_SHOUT_SECOND", false, Me, Game.GetHero());
                        HelpLevel = 2;
                        break;
                    case 2:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_SHOUT_THIRD", false, Me, Game.GetHero());
                        HelpLevel = 3;
                        break;
                    case 3:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_SHOUT_FOURTH", false, Me, Game.GetHero());
                        HelpLevel = 2;
                        break;
                    }
                    HelpTimer = 10;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (seh_me.IsValid())
                        seh_me.Release();
                    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_HELP", GROUP_SELECT_NONE, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                }
                if (ParentClass.PlayGuardTooCloseCutscene) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (seh_me.IsValid())
                        seh_me.Release();
                    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_CLOSE", GROUP_SELECT_NONE, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    ParentClass.PlayGuardTooCloseCutscene = false;
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            seh_me.Release();
        }
#else
        virtual void Main();                                             // slot 1 0x00D07E50
#endif
        virtual void Init();                                             // slot 2 0x00D07DD0
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_GAMEMASTER
    // Retail opt-in (chunk 852): Ego_r.pdb CBCGameMaster (36 bytes = the retail new size in Alloc 0x00D066B0: CEntityScriptBase 0x14,
    //   ParentClass +0x14, PMasterData +0x18, AIState +0x1c, GivenPass +0x20 -- Init 0x00D06760 clears [ecx+20h], Main 0x00D067A0
    //   reads [esi+20h]); vtable 0x012C8DE4: 0 scalar deleting dtor 0x00D06780, 1 Main 0x00D067A0, 2 Init 0x00D06760,
    //   3 GetParentScript 0x00D06750, 4 OnPersist 0x00D0EE10, 5 OnPredicateFail 0x00D06770, 6 CEntityScriptBase::OnInterrupted
    //   0x00CDEBE0. Names: Ego_r.pdb / FableWin.pdb ?<Name>@CBCGameMaster@CQ_BanditCampBossBattleScript@NScript@@. Declarations only.
    class CBCGameMaster : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D066B0
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D06750
    private:
        virtual void Main();                                             // slot 1 0x00D067A0
        virtual void Init();                                             // slot 2 0x00D06760
        virtual void OnPersist(CPersistContext&);                        // slot 4 0x00D0EE10
        virtual void OnPredicateFail();                                  // slot 5 0x00D06770
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    private:
        long AIState;                                                    // +0x1c
        bool GivenPass;                                                  // +0x20
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_FORGER
    // Retail opt-in (chunk 806): Ego_r.pdb CBanditForger (32 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18,
    //   GivenPass +0x1c -- Main 0x00D0C410 reads and sets [esi+1Ch]); vtable 0x012C9700: 0 scalar deleting dtor 0x00D0C370, 1 Main
    //   0x00D0C410, 2 Init 0x00D0C390, 3 GetParentScript 0x00D0C360, 4 OnPersist 0x00D0EE40; Alloc 0x00D0C2C0 (allocates 0x20 and
    //   stores the vtable). Names: Ego_r.pdb / FableWin.pdb ?<Name>@CBanditForger@CQ_BanditCampBossBattleScript@NScript@@ (Main / Init
    //   private EAEXXZ). Declarations only; existing includers do not define the macro.
    class CBanditForger : public CEntityScriptBase {
    public:
#if defined(FABLE_RETAIL_BANDIT_FORGER_INLINE_PASS31) || defined(FABLE_RETAIL_BANDIT_FORGER_FACTORY_PASS31)   // FACTORY: ctor + Alloc alone (HP1, row 0x00D0C2C0)
        CBanditForger(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing)
          : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) {
            return CCountedPointer<CEntityScriptBase>(new CBanditForger(parent,data,thing));
        }   // 0x00D0C2C0
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D0C2C0
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D0C360
#ifdef FABLE_RETAIL_BANDIT_FORGER_ONPERSIST_PRIVATE
        // Opt-in, off by default: Ego_r.pdb and FableWin.pdb have the function private (EAEXAAVCPersistContext@@@Z). The slot order stays.
    private:
#endif
        virtual void OnPersist(CPersistContext&);                        // slot 4 0x00D0EE40
    private:
#ifdef FABLE_RETAIL_BANDIT_FORGER_INLINE_PASS31
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            bool TalkedTo=false;
            bool HasPass=true;
            bool PsstAmount=false;
            bool NotAttacked=true;
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game.StartScriptingEntity(Me,seh_me,SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CTimer ForgeTimer;
            ForgeTimer=0;
            if (!GivenPass) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.GiveThingHeroRewardItem(Me,"OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS","");
                GivenPass=true;
            }
            while (!TalkedTo && NotAttacked) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO")) || Game.AreEntitiesEnemies(Me,Game.GetHero())) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    NotAttacked=false;
                }
                if (ForgeTimer<=0 && IsDistanceBetweenThingsUnder(Game.GetHero(),Me,10.0f) && !ParentClass.Gate2Open && !Game.IsObjectInThingsPossession("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",Game.GetHero())) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    Game.EntitySetFacingAngleTowardsThing(Me,Game.GetHero(),false);
                    seh_me.PlayAnimation("ST_WAVE_SPECIAL_02",false,false,false,true,NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations,false,false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    if (!PsstAmount) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        long Conversation=Game.AddNewConversation(Me,false,false);
                        Game.AddPersonToConversation(Conversation,Game.GetHero());
                        Game.AddLineToConversation(Conversation,"TEXT_QST_009_FORGER_ASIDE_FIRST",false,Me,Game.GetHero());
                        PsstAmount=true;
                    }
                    else {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        long Conversation=Game.AddNewConversation(Me,false,false);
                        Game.AddPersonToConversation(Conversation,Game.GetHero());
                        Game.AddLineToConversation(Conversation,"TEXT_QST_009_FORGER_ASIDE_SECOND",false,Me,Game.GetHero());
                        PsstAmount=false;
                    }
                    ForgeTimer=10;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("",speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (ParentClass.Gate2Open) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                            seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_EARLY_NOT_NEED",GROUP_SELECT_NONE,false,true,false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                    }
                    else if (Game.IsObjectInThingsPossession("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",Game.GetHero())) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                            seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_EARLY_GOT_PASS",GROUP_SELECT_NONE,false,true,false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                    }
                    else {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                            seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_CHAT",GROUP_SELECT_NONE,false,true,false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                        Game.GiveHeroYesNoQuestion("TEXT_QST_009_FORGER_CHAT_QUESTION","TEXT_OBJECT_HERO_ANSWER_YES","TEXT_OBJECT_HERO_ANSWER_NO","",true);
                        long answer=Game.MsgIsQuestionAnsweredYesOrNo();
                        while (answer<0) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            answer=Game.MsgIsQuestionAnsweredYesOrNo();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (answer==1) {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            if (Game.GetHeroGold()<pGlobalScriptDef->BAC_ForgerGoldAmount) {
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                    seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_FAILED",GROUP_SELECT_NONE,false,true,false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                            }
                            else {
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                    seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_SUCCESS",GROUP_SELECT_NONE,false,true,false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                                Game.GiveHeroObject("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",-1,false);
                                Game.GiveHeroGold(-pGlobalScriptDef->BAC_ForgerGoldAmount);
                                Game.EntityGiveGold(Me,pGlobalScriptDef->BAC_ForgerGoldAmount);
                                Game.RemoveItemFromContainer(Me,"OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS");
                                HasPass=false;
                                Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_SMALL);
                                Game.ClearThingHasInformation(Me);
                            }
                        }
                        else {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_TURNED_DOWN",GROUP_SELECT_NONE,false,true,false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                        }
                    }
                    TalkedTo=true;
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (HasPass && NotAttacked) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO")) || Game.AreEntitiesEnemies(Me,Game.GetHero())) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    NotAttacked=false;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("",speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (ParentClass.Gate2Open || Game.IsObjectInThingsPossession("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",Game.GetHero())) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                            seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_LATE_NOT_NEED",GROUP_SELECT_NONE,false,true,false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                    }
                    else {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        Game.GiveHeroYesNoQuestion("TEXT_QST_009_FORGER_SECOND_QUESTION","TEXT_OBJECT_HERO_ANSWER_YES","TEXT_OBJECT_HERO_ANSWER_NO","",true);
                        long answer=Game.MsgIsQuestionAnsweredYesOrNo();
                        while (answer<0) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            answer=Game.MsgIsQuestionAnsweredYesOrNo();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (answer==1) {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            if (Game.GetHeroGold()<pGlobalScriptDef->BAC_ForgerGoldAmount) {
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                    seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_SECOND_FAIL",GROUP_SELECT_NONE,false,true,false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                            }
                            else {
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                    seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_SUCCESS",GROUP_SELECT_NONE,false,true,false);
                                    while (seh_me.IsPerformingScriptTask()) {
                                        Game.NewScriptFrame();
                                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                    }
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                                Game.GiveHeroObject("OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS",-1,false);
                                Game.GiveHeroGold(-pGlobalScriptDef->BAC_ForgerGoldAmount);
                                Game.EntityGiveGold(Me,pGlobalScriptDef->BAC_ForgerGoldAmount);
                                Game.RemoveItemFromContainer(Me,"OBJECT_RESIDENTIAL_BANDIT_CAMP_PASS");
                                Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_SMALL);
                                Game.ClearThingHasInformation(Me);
                                HasPass=false;
                            }
                        }
                        else {
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            if (Game.GetHealth(seh_me.GetScriptThing())>0.0f) {
                                seh_me.Speak(Game.GetHero(),"TEXT_QST_009_FORGER_TURNED_DOWN",GROUP_SELECT_NONE,false,true,false);
                                while (seh_me.IsPerformingScriptTask()) {
                                    Game.NewScriptFrame();
                                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                                }
                                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                            }
                        }
                    }
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (!NotAttacked) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.ClearThingHasInformation(Me);
                Game.GiveThingBestEnemyTarget(Me,Game.GetHero());
            }
            if (seh_me.IsValid()) seh_me.Release();
            for (;;) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
                                                     // slot 1 0x00D0C410
#else
        virtual void Main();                                             // slot 1 0x00D0C410
#endif
        virtual void Init();                                             // slot 2 0x00D0C390
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    private:
        bool GivenPass;                                                  // +0x1c
    };
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CAMPHOSTAGEGUARD
    // Retail opt-in (chunk 812): Ego_r.pdb CCampHostageGuard (32 bytes: CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18,
    //   DropPass +0x1c); vtable 0x012C9130 (stored by the landed Alloc 0x00D08E50): 0 scalar deleting dtor 0x00D08FF0, 1 Main 0x00D09010,
    //   2 Init 0x00D08F00, 3 GetParentScript 0x00D08EF0, 4 CEntityScriptBase::OnPersist 0x00CDEBC0, 5 OnPredicateFail 0x00D08FB0,
    //   6 CEntityScriptBase::OnInterrupted 0x00CDEBE0. Ego_r.pdb / FableWin.pdb ?Main@ / ?Init@ / ?OnPredicateFail@CCampHostageGuard@
    //   CQ_BanditCampBossBattleScript@NScript@@EAEXXZ (private). Declarations only; existing includers do not define the macro.
    class CCampHostageGuard : public CEntityScriptBase {
    public:
#if defined(FABLE_RETAIL_HOSTAGE_GUARD_INLINE_PASS31) || defined(FABLE_RETAIL_HOSTAGE_GUARD_FACTORY_PASS31)   // FACTORY: ctor + Alloc alone (HP1, row 0x00D08E50)
        CCampHostageGuard(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing)
          : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) {
            return CCountedPointer<CEntityScriptBase>(new CCampHostageGuard(parent,data,thing));
        }   // 0x00D08E50
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BanditCampBossBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D08E50
#endif
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D08EF0
    private:
#ifdef FABLE_RETAIL_HOSTAGE_GUARD_INLINE_PASS31
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CTimer GoadingTimer;
            GoadingTimer = 0;
            long GoadLevel = 0;
            bool SpokenTo = false;
            CScriptThing Hostage = Game.GetNearestWithScriptName(Me, "CampHostage");
            Game.EntitySetFacingAngleTowardsThing(Me, Hostage, false);
            long MarkerAt = 1;
            bool Turning = false;
            CTimer TurnTimer;
            DropPass = true;
            while (!ParentClass.HostagesRescued) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (Game.MsgOnHeroPickedPocket(Me)) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    DropPass = false;
                }
                if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 7.0f) && IsDistanceBetweenThingsUnder(Me, Hostage, 12.0f) && GoadingTimer.GetTime() <= 0) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    long Conversation = Game.AddNewConversation(Me, false, false);
                    Game.AddPersonToConversation(Conversation, Hostage);
                    switch (GoadLevel) {
                    case 0:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_FIRST", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 1:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_SECOND", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 2:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_THIRD", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 3:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_FOURTH", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 4:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_FIFTH", false, Me, Hostage);
                        GoadLevel++;
                        break;
                    case 5:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_SIXTH", false, Me, Hostage);
                        GoadLevel = 6;
                        break;
                    case 6:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_SEVENTH", false, Me, Hostage);
                        GoadLevel = 5;
                        break;
                    }
                    GoadingTimer = 10;
                }
                if (MarkerAt == 1) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (IsDistanceBetweenThingsOver(Me, Game.GetThingWithScriptName("GuardFirstMarker"), 2.0f) && !seh_me.IsPerformingScriptTask()) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        seh_me.MoveToPosition(Game.GetThingWithScriptName("GuardFirstMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        if (TurnTimer.GetTime() <= 0) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (!Turning) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Turning = true;
                                TurnTimer = 10;
                            } else {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Turning = false;
                                MarkerAt = 2;
                            }
                        }
                    }
                } else {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    if (IsDistanceBetweenThingsOver(Me, Game.GetThingWithScriptName("GuardSecondMarker"), 2.0f) && !seh_me.IsPerformingScriptTask()) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        seh_me.MoveToPosition(Game.GetThingWithScriptName("GuardSecondMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        if (TurnTimer.GetTime() <= 0) {
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                            if (!Turning) {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Turning = true;
                                TurnTimer = 10;
                            } else {
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                                Turning = false;
                                MarkerAt = 1;
                            }
                        }
                    }
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    seh_me.ClearCommands();
                    if (!SpokenTo) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_FIRST_CHAT", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        Game.EntitySetFacingAngleTowardsThing(Me, Hostage, false);
                        SpokenTo = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_SECOND_CHAT", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        Game.EntitySetFacingAngleTowardsThing(Me, Hostage, false);
                    }
                }
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")) || ParentClass.HostageKilled) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.ClearThingHasInformation(Me);
                    Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                    if (seh_me.IsValid())
                        seh_me.Release();
                    while (true) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            SpokenTo = false;
            Game.ClearThingHasInformation(Me);
            for (; !false; Game.NewScriptFrame()) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (IsDistanceBetweenThingsOver(Me, Game.GetThingWithScriptName("GuardFirstMarker"), 2.0f) && !seh_me.IsPerformingScriptTask()) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    seh_me.MoveToPosition(Game.GetThingWithScriptName("GuardFirstMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
                }
                if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 7.0f) && IsDistanceBetweenThingsUnder(Me, Game.GetThingWithScriptName("GuardFirstMarker"), 12.0f) && GoadingTimer.GetTime() <= 0) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    long Conversation = Game.AddNewConversation(Me, false, false);
                    Game.AddPersonToConversation(Conversation, Game.GetHero());
                    switch (GoadLevel) {
                    case 0:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_FIRST", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 1:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_SECOND", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 2:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_THIRD", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 3:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_FOURTH", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 4:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_FIFTH", false, Me, Game.GetHero());
                        GoadLevel++;
                        break;
                    case 5:
                        Game.AddLineToConversation(Conversation, "TEXT_QST_009_HOSTAGE_GUARD_LATE_CONVO_SIXTH", false, Me, Game.GetHero());
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (true) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    GoadingTimer = 10;
                }
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    seh_me.ClearCommands();
                    if (!SpokenTo) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_LATE_SPEAK_FIRST", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        SpokenTo = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_LATE_SPEAK_SECOND", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                    }
                }
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    seh_me.ClearCommands();
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_009_HOSTAGE_GUARD_LATE_HIT", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        if (seh_me.IsValid())
                            seh_me.Release();
                    }
                    while (true) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
#else
        virtual void Main();                                             // slot 1 0x00D09010
#endif
        virtual void Init();                                             // slot 2 0x00D08F00
        virtual void OnPredicateFail();                                  // slot 5 0x00D08FB0
    protected:
        NScript::CQ_BanditCampBossBattleScript & ParentClass;            // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    private:
        bool DropPass;                                                   // +0x1c
    };
#endif
};
}
FABLE_STATIC_ASSERT_AT(220, sizeof(NScript::CQ_BanditCampBossBattleScript) == 0x70);
FABLE_STATIC_ASSERT_AT(221, sizeof(NScript::CQ_BanditCampBossBattleScript::CGate3Guard) == 0x1c);
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_BANDITKING
FABLE_STATIC_ASSERT_AT(223, sizeof(NScript::CQ_BanditCampBossBattleScript::CBanditKing) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_FORGER
FABLE_STATIC_ASSERT_AT(226, sizeof(NScript::CQ_BanditCampBossBattleScript::CBanditForger) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS
FABLE_STATIC_ASSERT_AT(248, sizeof(NScript::CQ_BanditCampBossBattleScript::CCROWDBANDITS) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE
FABLE_STATIC_ASSERT_AT(229, sizeof(NScript::CQ_BanditCampBossBattleScript::CCampHostage) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_GAMEMASTER
FABLE_STATIC_ASSERT_AT(232, sizeof(NScript::CQ_BanditCampBossBattleScript::CBCGameMaster) == 0x24);
#endif

#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_ASSASSINMARKER
FABLE_STATIC_ASSERT_AT(224, sizeof(NScript::CQ_BanditCampBossBattleScript::CAssassinMarker) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_ASSASSIN1
FABLE_STATIC_ASSERT_AT(237, sizeof(NScript::CQ_BanditCampBossBattleScript::CAssassin1) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CAMPHOSTAGEGUARD
FABLE_STATIC_ASSERT_AT(236, sizeof(NScript::CQ_BanditCampBossBattleScript::CCampHostageGuard) == 0x20);
#endif
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_BANDITCAMPBOSSBATTLESCRIPT_H
