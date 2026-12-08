// NScript::CQ_GuildTrainingScript::RunTutorials() -- the guild-training tutorial thread: retire the woods / guild training quests left
// active, then walk GameState through the lessons (0 seal taken -> 1 pre-melee: straw dummy, apples, wait out Q_GuildTrainingPreMelee ->
// 3 melee: apprentice outfit, expressions, tattoo cards off Xbox, wait out Q_GuildTrainingMelee -> 5 skill -> 7 will -> 9), recreating
// each lesson's apprentices when the state is past it; then departure: wait out Q_GuildTrainingDeparture and the guild complex, play
// CS_GUILD_DEPARTURE_EXIT_WOODS, the ceremony (seal), open the secret bookcase exit, grant the end-of-guild XP and clothes, the save-XP
// cutscenes (nag line every 10 s until the hero leaves the experience screen), hand control back, clear the apples, complete the quest
// and show the "The Guild" tutorial.
// Leaf: ?RunTutorials@CQ_GuildTrainingScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D45DD0, 14610 bytes, thiscall, no EH frame, frame 0x94; every terminate check jumps into one
//   shared epilogue chain (~vector 0x008AC970, ~CScriptThing, ~CTimer 0x00CD4470, then the three function-scope things).
// Identity: Ego_r.pdb + FableWin.pdb ?RunTutorials@CQ_GuildTrainingScript@NScript@@QAEXXZ; spawned by Main 0x00D3BC60 ("RunTutorials").
// Callees: CCharString 0x0099EBF0 / 0x0099EAE0, ~CScriptThing 0x004AA840 (first temporary expanded), ~CBaseClass 0x0099A2E0, operator
//   delete 0x00BFE9BC, CTimer 0x00CD4450 / 0x00CD4470, scripted-thing handle ctor 0x007E72A0 / IsValid 0x00CD23B9 / Release 0x00CD2770 /
//   operator= 0x008ABD10 / dtor 0x007E74D0, movie ctor 0x006E7B60 / dtor 0x006E7B80, cast map ctor 0x00CDBF70 / dtor 0x00CDBFB0 /
//   operator[] 0x00CD3D2E, ~vector<CScriptThing> 0x008AC970, __ftol2, RunCutsceneMacro 0x00CBFB7D, AddLogbookTutorialEntry 0x00CBE9EE,
//   IsActiveThreadTerminating 0x00CB7940, the members RunSaveXPCutscene 0x00D496F0 / RunSaveXPCutscene2 0x00D49A20 /
//   RunCeremonyCutscene 0x00D49D50 (Ego_r.pdb + FableWin.pdb, landed rows with local class models; header opt-in FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_RUNTUTORIALS,
//   declarations only); the game interface (+0x40) and pDSTGame timer slots; CScriptThing GetPos (6), GetAngleXY (10),
//   SetToKillOnLevelUnload (70), IsAlive (75).
// Layout (retail offsets): GameState +0x48, DomeCutsceneStart +0x4e (engine/CQ_GuildTrainingScript.h); MasterScriptData (+0x44)
//   ScorpionsDestroyed +0x9c, ScorpionsDestroyedCutscenePlayed +0x9d, SkillTrainingStarted +0x9e, MovingDummiesNeeded +0xa0;
//   pGlobalScriptDef->GUI_EndGuildXP +0xf1c (float, __ftol2).
// Shape: generated-script form (a terminate check opens each block and follows each wait loop). The quest waits test
//   `IsQuestActive(...) != false` (retail `test al,al; setne bl`; the plain test keeps `mov bl,al`); the secret bookcase is the door the
//   departure opens (OpenDoor / SetThingPersistent on it, which also gives retail's frame order: bookcase +0x38, exit +0x44, doors +0x2c);
//   the second FadeScreenOut is (0.0f, 0.5f). Locals named descriptively (no source).
#include "fable_compiler.h"
// Inline-budget: the existing per-TU opt-in FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR (a plain inline pause ctor is
//   called out of line here: NEQ at +0x2af7); retail expands it (Game kept in edi across the cutscene).
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
// Retail calls the handle and movie ctor / dtor COMDATs at every site (0x007E72A0 / 0x007E74D0, 0x006E7B60 / 0x006E7B80): the existing
//   per-TU out-of-line opt-ins declare them (leaf EQ either way; without them the object emits ??_G copies that differ from the landed
//   emitters' 15-instruction form).
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP
// The cast map's operator[] 0x00CD3D2E (insert / pair inside it), _M_erase 0x00CD344A and the tree dtor (clear 0x00CD3699) are other rows'
//   COMDATs: declaration only here (existing macros, as the landed 0x00D55E90; without them the object emits NEQ pick-any copies).
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_RUNTUTORIALS
#include "engine/EHeroAbility.h"
#include "engine/ETutorialCategory.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CTimer.h"
#include "engine/CQ_GuildTrainingScript.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
extern CGameScriptInterfaceBase* pDSTGame;                 // 0x0143E8F8
void FABLE_FASTCALL AddLogbookTutorialEntry(const CCharString&);     // 0x00CBE9EE
template<> std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::map();              // 0x00CDBF70
template<> std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::~map();             // 0x00CDBFB0
inline CScriptThing::~CScriptThing() { }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
// Inline-budget: a plain inline operator= / GetTime is called out of line at this row (the out-of-line COMDATs; v1 14530 B, logged):
//   retail expands both at every site, as the landed 0x00E83D50 / 0x00F1CCE0 (FABLE_FORCEINLINE).
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define TE_T if (IsActiveThreadTerminating()) return
#define REMOVE_IF_ALIVE(name) if (Game->GetThingWithScriptName(name).IsAlive()) { TE_T; Game->RemoveThing(Game->GetThingWithScriptName(name), false, true); }
#define TAKE_IF_HELD(name) if (Game->IsObjectInThingsPossession(name, Game->GetHero())) { TE_T; Game->TakeObjectFromHero(name); }
#define DEACTIVATE_IF_ACTIVE(name) if (Game->IsQuestActive(name)) { TE_T; Game->DeactivateQuestLater(name, 0); Game->NewScriptFrame(); TE_T; }
#define WAIT_QUEST(name) Game->NewScriptFrame(); TE_T; while (Game->IsQuestActive(name) != false) { Game->NewScriptFrame(); TE_T; } TE_T;

void NScript::CQ_GuildTrainingScript::RunTutorials()
{
    CScriptThing bookcase = Game->GetThingWithScriptName("SecretBookcase");
    CScriptThing exitPoint = Game->GetNearestWithDefName(bookcase, "REGION_EXIT_POINT");
    Game->SetRegionExitAsActive(exitPoint, false);
    Game->SetExperienceSpendingAsEnabled(false);
    Game->SetHeroSleepingAsEnabled(false);
    CScriptThing guildDoors = Game->GetThingWithScriptName("GuildDoors");
    Game->MiniMapAddMarker(Game->GetThingWithScriptName("TheRealGuildmaster"), "HUD_ORB_QUEST_CORE");
    DEACTIVATE_IF_ACTIVE("Q_GuildTrainingWoodsDeparture")
    DEACTIVATE_IF_ACTIVE("Q_GuildTrainingWoodsMelee")
    DEACTIVATE_IF_ACTIVE("Q_GuildTrainingWoodsWill")
    DEACTIVATE_IF_ACTIVE("Q_GuildTrainingDeparture")
    DEACTIVATE_IF_ACTIVE("Q_GuildTrainingMelee")
    DEACTIVATE_IF_ACTIVE("Q_GuildTrainingSkill")
    if (GameState == 0) {
        TE_T;
        Game->SetThingAsUsable(guildDoors, false);
        Game->SetThingPersistent(guildDoors, true);
        TAKE_IF_HELD("OBJECT_GUILD_SEAL_1")
        GameState = 1;
    }
    Game->SetTeleporterAsActive(Game->GetThingWithScriptName("HERO_GUILD_TELEPORT_MARKER"), false);
    REMOVE_IF_ALIVE("MeleeOpponent")
    if (GameState == 1) {
        TE_T;
        MasterScriptData->ScorpionsDestroyed = false;
        MasterScriptData->ScorpionsDestroyedCutscenePlayed = false;
        MasterScriptData->SkillTrainingStarted = false;
        if (!Game->GetThingWithScriptName("PreMeleeDummy").IsAlive()) {
            TE_T;
            Game->CreateObject("OBJECT_STRAW_DUMMY_01", Game->GetThingWithScriptName("PreMeleeDummyMarker").GetPos(), "PreMeleeDummy");
            Game->EntitySetFacingAngle(Game->GetThingWithScriptName("PreMeleeDummy"), Game->GetThingWithScriptName("PreMeleeDummyMarker").GetAngleXY(), true);
        }
        REMOVE_IF_ALIVE("MeleeApprentice")
        REMOVE_IF_ALIVE("CombatApprentice")
        REMOVE_IF_ALIVE("SkillApprentice")
        REMOVE_IF_ALIVE("WillApprentice")
        REMOVE_IF_ALIVE("BirdKiller")
        TAKE_IF_HELD("OBJECT_HERO_STICK")
        Game->SetCategoryActivity("Sweet Kid", true);
        if (!Game->IsQuestActive("Q_GuildTrainingPreMelee")) {
            TE_T;
            Game->ActivateQuest("Q_GuildTrainingPreMelee");
            Game->SetQuestAsPersistent("Q_GuildTrainingPreMelee", false);
            Game->NewScriptFrame();
            TE_T;
            std::vector<CScriptThing> appleMarkers;
            Game->GetAllThingsWithScriptName("AppleMarker", appleMarkers);
            for (unsigned long i = 0; i < appleMarkers.size(); ++i) {
                TE_T;
                CScriptThing apple = Game->CreateObject("OBJECT_APPLE_RED_01", appleMarkers[i].GetPos(), "");
                Game->SetThingPersistent(apple, true);
                Game->SetThingPersistent(appleMarkers[i], true);
                Game->RemoveThing(appleMarkers[i], false, true);
            }
            TE_T;
        }
        while (Game->IsQuestActive("Q_GuildTrainingPreMelee") != false) {
            Game->NewScriptFrame();
            TE_T;
        }
        TE_T;
        if (Game->IsQuestActive("Q_GuildTrainingWoodsMelee")) {
            TE_T;
            Game->DeactivateQuestLater("Q_GuildTrainingWoodsMelee", 0);
        }
        Game->SetCategoryActivity("Sweet Kid", false);
        GameState = 3;
        Game->GiveHeroGold(50);
    } else {
        TE_T;
        REMOVE_IF_ALIVE("PreMeleeDummy")
        REMOVE_IF_ALIVE("PreMeleeWhisper")
    }
    if (GameState == 3) {
        TE_T;
        TAKE_IF_HELD("OBJECT_IRON_LONGSWORD")
        TAKE_IF_HELD("OBJECT_IRON_KATANA")
        MasterScriptData->SkillTrainingStarted = false;
        REMOVE_IF_ALIVE("MeleeApprentice")
        REMOVE_IF_ALIVE("CombatApprentice")
        REMOVE_IF_ALIVE("SkillApprentice")
        REMOVE_IF_ALIVE("WillApprentice")
        REMOVE_IF_ALIVE("BirdKiller")
        Game->SetCategoryActivity("Wannabe Hero", true);
        Game->SetCategoryActivity("Young Apprentice", true);
        Game->SetCategoryActivity("Young Annoyance", true);
        Game->TurnCreatureInto(Game->GetHero(), "CREATURE_HERO");
        Game->GiveHeroExpression("EXPRESSION_FART", -1, true);
        Game->GiveHeroExpression("EXPRESSION_BELCH", -1, true);
        Game->GiveHeroExpression("EXPRESSION_GIGGLE", -1, true);
        Game->GiveHeroExpression("EXPRESSION_FLIRT", -1, true);
        Game->GiveHeroExpression("EXPRESSION_COSSACK", -1, true);
        if (!Game->IsXbox()) {
            TE_T;
            Game->GiveHeroObject("OBJECT_TATTOO_CARD_CHEST_CUSTOM_01", -1, true);
            Game->GiveHeroObject("OBJECT_TATTOO_CARD_BACK_CUSTOM_01", -1, true);
            Game->GiveHeroObject("OBJECT_TATTOO_CARD_ARMS_CUSTOM_01", -1, true);
            Game->GiveHeroObject("OBJECT_TATTOO_CARD_LEGS_CUSTOM_01", -1, true);
            Game->GiveHeroObject("OBJECT_TATTOO_CARD_FACE_CUSTOM_01", -1, true);
        }
        Game->EntitySetAsOpinionSource(Game->GetHero(), "OPINION_SOURCE_HERO_AS_APPRENTICE");
        Game->SetHeroAsTeenager(true);
        Game->SetHeroAsApprentice(true);
        Game->GiveHeroAbility(HERO_ABILITY_LIGHTNING_SPELL, false);
        if (!Game->IsQuestActive("Q_GuildTrainingMelee")) {
            TE_T;
            Game->ActivateQuest("Q_GuildTrainingMelee");
            Game->SetQuestAsPersistent("Q_GuildTrainingMelee", false);
        }
        WAIT_QUEST("Q_GuildTrainingMelee")
        Game->RemoveQuestCardFromGuild("Q_GuildTraining");
        Game->SetCategoryActivity("Complete Melee", true);
        GameState = 5;
    } else {
        TE_T;
        if (!Game->GetThingWithScriptName("CombatApprentice").IsAlive()) {
            TE_T;
            Game->CreateCreature("CREATURE_GUILD_EVIL_APPRENTICE_MALE", Game->GetThingWithScriptName("CombatApprenticeMarker").GetPos(), "CombatApprentice", false);
            Game->GetThingWithScriptName("CombatApprentice").SetToKillOnLevelUnload(false);
        }
    }
    if (GameState == 5) {
        TE_T;
        TAKE_IF_HELD("OBJECT_YEW_LONGBOW")
        TAKE_IF_HELD("OBJECT_YEW_CROSSBOW")
        MasterScriptData->SkillTrainingStarted = false;
        MasterScriptData->MovingDummiesNeeded = false;
        REMOVE_IF_ALIVE("MeleeApprentice")
        Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE", Game->GetThingWithScriptName("M_MeleeOpponentStand").GetPos(), "MeleeApprentice", false);
        REMOVE_IF_ALIVE("SkillApprentice")
        REMOVE_IF_ALIVE("WillApprentice")
        REMOVE_IF_ALIVE("BirdKiller")
        if (!Game->IsQuestActive("Q_GuildTrainingSkill")) {
            TE_T;
            Game->ActivateQuest("Q_GuildTrainingSkill");
            Game->SetQuestAsPersistent("Q_GuildTrainingSkill", false);
        }
        WAIT_QUEST("Q_GuildTrainingSkill")
        Game->SetCategoryActivity("Complete Skill", true);
        GameState = 7;
    } else {
        TE_T;
        MasterScriptData->SkillTrainingStarted = true;
        MasterScriptData->MovingDummiesNeeded = true;
        if (!Game->GetThingWithScriptName("SkillApprentice").IsAlive()) {
            TE_T;
            Game->CreateCreature("CREATURE_GUILD_EVIL_APPRENTICE_MALE", Game->GetThingWithScriptName("SkillApprenticeMarker").GetPos(), "SkillApprentice", false);
            Game->GetThingWithScriptName("SkillApprentice").SetToKillOnLevelUnload(false);
        }
        if (!Game->GetThingWithScriptName("BirdKiller").IsAlive()) {
            TE_T;
            Game->CreateCreature("CREATURE_GUILD_EVIL_APPRENTICE_MALE", Game->GetThingWithScriptName("BirdKillerMarker").GetPos(), "BirdKiller", false);
        }
    }
    if (GameState == 7) {
        TE_T;
        Game->GiveHeroAbility(HERO_ABILITY_LIGHTNING_SPELL, false);
        REMOVE_IF_ALIVE("MeleeApprentice")
        Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE", Game->GetThingWithScriptName("M_MeleeOpponentStand").GetPos(), "MeleeApprentice", false);
        if (!Game->IsQuestActive("Q_GuildTrainingWill")) {
            TE_T;
            Game->ActivateQuest("Q_GuildTrainingWill");
        }
        WAIT_QUEST("Q_GuildTrainingWill")
        Game->SetCategoryActivity("Complete Will", true);
        GameState = 9;
    } else {
        TE_T;
        if (!Game->GetThingWithScriptName("WillApprentice").IsAlive()) {
            TE_T;
            Game->CreateCreature("CREATURE_GUILD_EVIL_APPRENTICE_MALE", Game->GetThingWithScriptName("WillApprenticeMarker").GetPos(), "WillApprentice", false);
            Game->GetThingWithScriptName("WillApprentice").SetToKillOnLevelUnload(false);
        }
    }
    REMOVE_IF_ALIVE("MeleeApprentice")
    Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER_APPRENTICE", Game->GetThingWithScriptName("MeleeApprenticeMarker").GetPos(), "MeleeApprentice", false);
    if (!Game->IsQuestActive("Q_GuildTrainingDeparture")) {
        TE_T;
        Game->ActivateQuest("Q_GuildTrainingDeparture");
        Game->SetQuestAsPersistent("Q_GuildTrainingDeparture", false);
    }
    WAIT_QUEST("Q_GuildTrainingDeparture")
    Game->SetQuestCardObjective("Q_GuildTraining", "TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_13", "HeroGuildComplexInside", "");
    while (!Game->IsLevelLoaded("HeroGuildComplex")) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    {
        CScriptThing guildmaster = Game->GetThingWithScriptName("TheRealGuildmaster");
        CScriptGameResourceObjectScriptedThingBase guildmasterHandle;
        if (guildmasterHandle.IsValid()) guildmasterHandle.Release();
        while (!Game->StartScriptingEntity(guildmaster, guildmasterHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            TE_T;
        }
        TE_T;
        CScriptGameResourceObjectScriptedThingBase heroHandle;
        if (heroHandle.IsValid()) heroHandle.Release();
        while (!Game->StartScriptingEntity(Game->GetHero(), heroHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            TE_T;
        }
        TE_T;
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = heroHandle;
        cast["GM"] = guildmasterHandle;
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities pauseEntities(*Game);
        Game->FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_GUILD_DEPARTURE_EXIT_WOODS", cast, 0, 0, false, true);
        Game->FixMovieSequenceCamera(false);
    }
    Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("FrescoDomeHSP"), false);
    DomeCutsceneStart = true;
    RunCeremonyCutscene();
    Game->GiveHeroObject("OBJECT_GUILD_SEAL_1", -1, true);
    DomeCutsceneStart = false;
    Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("HeroGuildComplexInsideHSP"), false);
    while (!Game->IsLevelLoaded("HeroGuildComplex")) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    Game->FadeScreenOut(0.5f, 0.0f, CRGBColour(0, 0, 0, 255));
    Game->OpenDoor(bookcase);
    Game->SetThingPersistent(bookcase, true);
    Game->SetRegionExitAsActive(exitPoint, true);
    Game->GiveHeroExperience((long)pGlobalScriptDef->GUI_EndGuildXP);
    Game->GiveHeroObject("OBJECT_HERO_BOOTS", -1, true);
    Game->GiveHeroObject("OBJECT_HERO_TROUSERS", -1, true);
    Game->GiveHeroObject("OBJECT_HERO_SHIRT", -1, true);
    Game->GiveHeroObject("OBJECT_HERO_GLOVES", -1, true);
    Game->NewScriptFrame();
    TE_T;
    Game->SetHeroAsWearing("OBJECT_HERO_BOOTS");
    Game->SetHeroAsWearing("OBJECT_HERO_TROUSERS");
    Game->SetHeroAsWearing("OBJECT_HERO_SHIRT");
    Game->SetHeroAsWearing("OBJECT_HERO_GLOVES");
    REMOVE_IF_ALIVE("SkillApprentice")
    REMOVE_IF_ALIVE("WillApprentice")
    Game->RemoveThing(Game->GetThingWithScriptName("MeleeApprentice"), false, true);
    Game->RemoveThing(Game->GetThingWithScriptName("CombatApprentice"), false, true);
    Game->RemoveThing(Game->GetThingWithScriptName("BirdKiller"), false, true);
    RunSaveXPCutscene();
    Game->SetIsPushableByHero(Game->GetThingWithScriptName("TheRealGuildmaster"), false);
    Game->SetQuestCardObjective("Q_GuildTraining", "TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_14", "HeroGuildComplexInside", "");
    CTimer nagTimer;
    nagTimer = 10;
    while (!Game->MsgOnLeavingExperienceSpendingScreen()) {
        Game->NewScriptFrame();
        TE_T;
        if (nagTimer.GetTime() == 0) {
            TE_T;
            long conversation = Game->AddNewConversation(Game->GetThingWithScriptName("TheRealGuildmaster"), false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, "TEXT_CS_028_LEAVING_TOUR_45", false, Game->GetThingWithScriptName("TheRealGuildmaster"), Game->GetHero());
            nagTimer = 10;
        }
    }
    TE_T;
    RunSaveXPCutscene2();
    Game->FadeScreenOut(0.0f, 0.5f, CRGBColour(0, 0, 0, 255));
    Game->EntityTeleportToThing(Game->GetThingWithScriptName("TheRealGuildmaster"), Game->GetThingWithScriptName("M_GuildmasterMarker"), false);
    while (!Game->IsHeroControlledByPlayer()) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    Game->EntityUnsetAsOpinionSource(Game->GetHero(), false);
    Game->SetHeroAsApprentice(false);
    Game->GiveHeroExpression("EXPRESSION_FOLLOW", -1, true);
    Game->GiveHeroExpression("EXPRESSION_WAIT", -1, true);
    Game->SetThingAsUsable(guildDoors, true);
    Game->SetHeroGuideToShowQuestCardsWhenSpokenTo(true);
    Game->RemoveThing(Game->GetThingWithScriptName("TheRealGuildmaster"), false, true);
    Game->RemoveThing(Game->GetThingWithScriptName("PreMeleeMaze"), false, true);
    Game->NewScriptFrame();
    TE_T;
    Game->NewScriptFrame();
    TE_T;
    Game->NewScriptFrame();
    TE_T;
    Game->NewScriptFrame();
    TE_T;
    Game->NewScriptFrame();
    TE_T;
    Game->FadeScreenIn();
    Game->SetTimeOfDay(10.0f);
    Game->SetWeaponOutCrimeEnabled(true);
    Game->SetGuardsIgnoreCrimes(false);
    CScriptThing guildInside = Game->GetNearestWithDefName(Game->GetHero(), "VILLAGE_GUILD_COMPLEX_INSIDE");
    Game->EnableGuards(guildInside, true);
    Game->SetHeroSleepingAsEnabled(true);
    while (Game->IsObjectInThingsPossession("OBJECT_APPLE_RED_01", Game->GetHero())) {
        Game->NewScriptFrame();
        TE_T;
        Game->TakeObjectFromHero("OBJECT_APPLE_RED_01");
    }
    TE_T;
    std::vector<CScriptThing> apples;
    Game->GetAllThingsWithDefName("OBJECT_APPLE_RED_01", apples);
    for (unsigned long a = 0; a < apples.size(); ++a) {
        TE_T;
        Game->RemoveThing(apples[a], false, true);
    }
    TE_T;
    Game->SetQuestAsCompleted(Game->GetActiveQuestName(), true, false, false);
    Game->NewScriptFrame();
    TE_T;
    Game->NewScriptFrame();
    TE_T;
    Game->NewScriptFrame();
    TE_T;
    Game->NewScriptFrame();
    TE_T;
    Game->NewScriptFrame();
    TE_T;
    AddLogbookTutorialEntry("TEXT_QST_LOG_GUILD_THEGUILD");
    if (Game->DisplayTutorial(TUTORIAL_CATEGORY_TAKING_QUESTS)) {
        TE_T;
        while (!Game->MsgIsTutorialClickedPast()) {
            Game->NewScriptFrame();
            TE_T;
        }
        TE_T;
    }
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}