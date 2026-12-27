// CQ_OrchardFarmRaidScript::Init() -- register the farm as a quest region of whichever side's quest is active, reset the master-data flags, the crate count, timers and mission state, pair the two crate teams as enemies with no carriers, set the fail reasons, then pick the hero's team, text prefix, objective and the minimap routes for the evil or the good quest
// Leaf: ?Init@CQ_OrchardFarmRaidScript@NScript@@UAEXXZ
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DCC140, 1298 bytes (int3 padded to 1312).
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0 / operator=(const char*) 0x0099EFE0, CWideString::operator=(const wchar_t*)
//   0x0099B800, CBaseClass 0x0099A2D0 / ~ 0x0099A2E0, operator delete 0x00BFE9BC; pDSTGame 0x0143E8F8
//   SetTimer (slot 89); Game slots 271 AddQuestRegion, 284 IsQuestActive, 296 SetQuestCardObjective, 354
//   MiniMapAllowRouteBetweenRegions.
// Layout (retail = Ego_r.pdb - 0x14, and -4 more after the 12-byte STLport CrateList): CrateCount +0x48, CommentTimer +0x4c,
//   DoneIntroduction +0x50 .. WhisperSpawned +0x52, MissionSucceeded +0x60, MissionFailed +0x64, FailReasons +0x68, HeroTeam
//   +0x78, BanditWavesSpawned +0x7c, TextSystemScriptCode +0x84, HeroMetWhisperBeforeFarm +0x88 .. WhisperInCutscene +0x8b,
//   Teams[2] +0x8c (0x40 each: TeamCrateCarrier +0x30, EnemyTeam +0x3c). CQ_SunnyvaleMasterData (no shift): OFBRCratesStolen
//   +0x109, OFBR_NoCratesWereStolen +0x10a, OrchardFarmBanditKilled +0x118, OrchardFarmGuardKilled +0x119.
// Shape: `X = CScriptThing();` is the landed CV_BordelloScript (0x00E399D0) temporary and the inline operator= and destructor of the shared CScriptThing.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); the class is the one of engine/CQ_OrchardFarmRaidScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_OrchardFarmRaidScript.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
inline CScriptThing::CScriptThing() { }

void NScript::CQ_OrchardFarmRaidScript::Init()
{
    if (Game->IsQuestActive("Q_OrchardFarmRaidGood"))
        Game->AddQuestRegion("Q_OrchardFarmRaidGood", "OrchardFarm");
    else
        Game->AddQuestRegion("Q_OrchardFarmRaidEvil", "OrchardFarm");
    MasterScriptData->OrchardFarmGuardKilled = false;
    MasterScriptData->OrchardFarmBanditKilled = false;
    HeroMetWhisperBeforeFarm = false;
    CrateCount = 0;
    MasterScriptData->OFBRCratesStolen = false;
    MasterScriptData->OFBR_NoCratesWereStolen = false;
    CommentTimer = 0;
    DoneIntroduction = false;
    HeroAtWrongEntrance = false;
    WhisperSpawned = false;
    MissionSucceeded = false;
    MissionFailed = 0;
    BanditWavesSpawned = 0;
    ShownCombatMultiplierTutorial = false;
    ShownCombatFlourishTutorial = false;
    WhisperInCutscene = false;
    Teams[0].EnemyTeam = &Teams[1];
    Teams[1].EnemyTeam = &Teams[0];
    Teams[0].TeamCrateCarrier = CScriptThing();
    Teams[1].TeamCrateCarrier = CScriptThing();
    FailReasons[0] = L"PROBLEM: Tell Ben problem with Orchard Farm fail reasons";
    FailReasons[1] = L"TEXT_QST_051_FAILED_HERO_KILLED";
    FailReasons[2] = L"TEXT_QST_051_FAILED_CRATES_STOLEN";
    FailReasons[3] = L"TEXT_QST_051_FAILED_TEAM_KILLED";
    if (Game->IsQuestActive("Q_OrchardFarmRaidEvil")) {
        HeroTeam = 1;
        TextSystemScriptCode = "TEXT_QST_051_";
        Game->SetQuestCardObjective("Q_OrchardFarmRaidEvil", "TEXT_QUEST_PROTECT_FARM_EVIL_OBJECTIVE_01", "", "HeroGuildComplexInside");
        Game->MiniMapAllowRouteBetweenRegions("OrchardFarm", "GreatwoodLake", false);
        Game->MiniMapAllowRouteBetweenRegions("OrchardFarm", "GreatwoodEntrance", true);
    } else if (Game->IsQuestActive("Q_OrchardFarmRaidGood")) {
        HeroTeam = 0;
        TextSystemScriptCode = "TEXT_QST_052_";
        Game->SetQuestCardObjective("Q_OrchardFarmRaidGood", "TEXT_QUEST_PROTECT_FARM_OBJECTIVE_01", "", "Greatwood");
        Game->MiniMapAllowRouteBetweenRegions("OrchardFarm", "GreatwoodEntrance", false);
        Game->MiniMapAllowRouteBetweenRegions("OrchardFarm", "GreatwoodLake", true);
    }
}
