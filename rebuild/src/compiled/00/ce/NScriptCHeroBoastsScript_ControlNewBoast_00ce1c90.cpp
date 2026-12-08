// NScript::CHeroBoastsScript::ControlNewBoast(long, CCharString) -- the boast thread spawned per boast made at a quest card: wait until the
// hero leaves the quest's start screen, then spawn the boast's watcher thread (one CSpawnedFunc1<CHeroBoastsScript, CCharString> per boast
// type, named after its member and given the quest name) and return.
// Leaf: ?ControlNewBoast@CHeroBoastsScript@NScript@@QAEXJVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE1C90, 8414 bytes, thiscall, `ret 8` (questName by value, destroyed on every exit), no EH frame;
//   two 32-bit destruction-flag words ([esp+0x10], [esp+0x08]) for the 41 conditional name temporaries inside the new-expressions.
// Identity: Ego_r.pdb + FableWin.pdb ?ControlNewBoast@CHeroBoastsScript@NScript@@QAEXJVCCharString@@@Z; bound at HEAD (caller 0x00CE1AF0).
//   The 41 boast members ?Boast...@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z: both PDB sets (each one).
// Callees: CCharString 0x0099EBF0 / copy 0x0099EC30 / 0x0099EAE0, operator new 0x00BFEA1A, CSpawnedFuncBase ctor 0x00CDD450,
//   CScriptBase::AddSpawnedFunction 0x00CB7E50, IsActiveThreadTerminating 0x00CB7940; through the interface (+0x40) slots 37
//   MsgOnLeavingQuestStartScreen and 7 NewScriptFrame. The CSpawnedFunc1 ctor is expanded (engine/CSpawnedFunc1.h, FORCEINLINE): vtable
//   0x012C3B88, Func +0x34, PClass +0x38, Par1 +0x3C (copied from the by-value argument temporary).
// Layout: no engine header for CHeroBoastsScript: declared here (BRIEF_COMMON, no-header precedent) over the shared
//   engine/CLevelScriptBase.h, from Ego_r.pdb CHeroBoastsScript (0x64: CLevelScriptBase<CQ_SunnyvaleMasterData> 0x5C + CurrentQuest +0x5C
//   + TheBoast +0x60; retail base 0x14 smaller). The row reads only Game (+0x40).
// Shape: generated-script form; an if / else-if chain over the boast values in retail order, each `{ terminate check; spawn }`, and a final
//   `else { terminate check; }` (retail 0x00CE3D57: the check's result unused, both arms reach the exit). The second argument is the
//   explicit temporary CCharString("") (the implicit conversion from "" builds it before the new-expression: 7529 v 8414).
// Per-TU opt-in (existing macro, no header change): FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY (without it the object emits a NEQ
//   ~CSpawnedFuncBase copy, 0x00CDD4C0; the leaf is EQ either way).
// Pick-any: pk_all 1 EQ (SuspendableProcess 0x00CE3D70) / 0 NEQ / 2 NOADDR (the expanded ctor's COMDAT and ??_G); the ??_G copy is
//   symeq bb36538a2f4e to the landed 0x00CE6C10 row's object (recompiled at $W HEAD).
// Names: the boast values are literal (no enumerator spelling found for most of them; the landed rows name 2, 8, 22, 25, 26, 30, 31, 35, 37).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
namespace NScript {
// No engine header: Ego_r.pdb CHeroBoastsScript (0x64 = CLevelScriptBase<CQ_SunnyvaleMasterData> 0x5C + CurrentQuest + TheBoast;
// retail 0x14 smaller).
class CHeroBoastsScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CCharString CurrentQuest;                                            // +0x48
    long TheBoast;                                                       // +0x4C
    void ControlNewBoast(long boast, CCharString questName);            // 0x00CE1C90
    void BoastDoQuestNaked(CCharString questName);
    void BoastUseOnlyFryingPan(CCharString questName);
    void BoastTakeNoDamage(CCharString questName);
    void BoastUseNoWeapons(CCharString questName);
    void BoastOrchardFarmNoArtefactsLost(CCharString questName);
    void BoastUseNoHealthPotions(CCharString questName);
    void BoastDarkwoodSaveAllTraders(CCharString questName);
    void BoastDarkwoodPickpocketedAllTraders(CCharString questName);
    void BoastMadBomberNoBombsExplode(CCharString questName);
    void BoastHobbeCavePerpertratorKilled(CCharString questName);
    void BoastHobbeCaveInnocentSacrificed(CCharString questName);
    void BoastHobbeCaveBoyUnharmed(CCharString questName);
    void BoastOrchardFarmKillNoBandits(CCharString questName);
    void BoastOrchardFarmKillNoGuards(CCharString questName);
    void BoastBreakSiegeNoAssistance(CCharString questName);
    void BoastBreakSiegeKilledLeader(CCharString questName);
    void BoastBanditCampKillNoBandits(CCharString questName);
    void BoastBanditCampKillManyBandits(CCharString questName);
    void BoastHobbeContestKillMoreHobbes(CCharString questName);
    void BoastGraveyardKillAllInnocents(CCharString questName);
    void BoastAmbushTradersKillAllGuards(CCharString questName);
    void BoastAmbushTradersKillAllTraders(CCharString questName);
    void BoastAmbushTradersKillNone(CCharString questName);
    void BoastAmbushTradersUnassisted(CCharString questName);
    void BoastBountyHuntTimeLimit(CCharString questName);
    void BoastBountyHuntDecapitation(CCharString questName);
    void BoastArenaShowNoMercy(CCharString questName);
    void BoastArenaShowMercy(CCharString questName);
    void BoastHangingTreeProtectAllGuards(CCharString questName);
    void BoastHangingTreeProtectAllBandits(CCharString questName);
    void BoastTCGDontKillAnyone(CCharString questName);
    void BoastTCGTimeLimit(CCharString questName);
    void BoastTCEKeepBanditFollowerAlive(CCharString questName);
    void BoastTCETimeLimit(CCharString questName);
    void BoastRansomVictimVictimNoDamage(CCharString questName);
    void BoastRansomVictimSaveVictim(CCharString questName);
    void BoastRansomVictimHaveVictimKilled(CCharString questName);
    void BoastRansomVictimKidnappersKilled(CCharString questName);
    void BoastMinionCampBriarNoDamage(CCharString questName);
    void BoastFireHeartFreeAllPrisoners(CCharString questName);
    void BoastFireHeartKillAllPrisoners(CCharString questName);
};
}   // namespace NScript
using NScript::CHeroBoastsScript;
#define TE_T if (IsActiveThreadTerminating()) return
#define SPAWN_BOAST(func) AddSpawnedFunction(new CSpawnedFunc1<CHeroBoastsScript, CCharString>(#func, 0, this, &CHeroBoastsScript::func, questName), CCharString(""))

void NScript::CHeroBoastsScript::ControlNewBoast(long boast, CCharString questName)
{
    while (!Game->MsgOnLeavingQuestStartScreen(questName)) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    if (boast == 1) {
        TE_T;
        SPAWN_BOAST(BoastDoQuestNaked);
    } else if (boast == 2) {
        TE_T;
        SPAWN_BOAST(BoastUseOnlyFryingPan);
    } else if (boast == 3) {
        TE_T;
        SPAWN_BOAST(BoastTakeNoDamage);
    } else if (boast == 6) {
        TE_T;
        SPAWN_BOAST(BoastUseNoWeapons);
    } else if (boast == 17) {
        TE_T;
        SPAWN_BOAST(BoastOrchardFarmNoArtefactsLost);
    } else if (boast == 8) {
        TE_T;
        SPAWN_BOAST(BoastUseNoHealthPotions);
    } else if (boast == 9) {
        TE_T;
        SPAWN_BOAST(BoastDarkwoodSaveAllTraders);
    } else if (boast == 10) {
        TE_T;
        SPAWN_BOAST(BoastDarkwoodPickpocketedAllTraders);
    } else if (boast == 20) {
        TE_T;
        SPAWN_BOAST(BoastMadBomberNoBombsExplode);
    } else if (boast == 21) {
        TE_T;
        SPAWN_BOAST(BoastHobbeCavePerpertratorKilled);
    } else if (boast == 22) {
        TE_T;
        SPAWN_BOAST(BoastHobbeCaveInnocentSacrificed);
    } else if (boast == 23) {
        TE_T;
        SPAWN_BOAST(BoastHobbeCaveBoyUnharmed);
    } else if (boast == 18) {
        TE_T;
        SPAWN_BOAST(BoastOrchardFarmKillNoBandits);
    } else if (boast == 19) {
        TE_T;
        SPAWN_BOAST(BoastOrchardFarmKillNoGuards);
    } else if (boast == 25) {
        TE_T;
        SPAWN_BOAST(BoastBreakSiegeNoAssistance);
    } else if (boast == 26) {
        TE_T;
        SPAWN_BOAST(BoastBreakSiegeKilledLeader);
    } else if (boast == 24) {
        TE_T;
        SPAWN_BOAST(BoastBanditCampKillNoBandits);
    } else if (boast == 27) {
        TE_T;
        SPAWN_BOAST(BoastBanditCampKillManyBandits);
    } else if (boast == 28) {
        TE_T;
        SPAWN_BOAST(BoastHobbeContestKillMoreHobbes);
    } else if (boast == 29) {
        TE_T;
        SPAWN_BOAST(BoastGraveyardKillAllInnocents);
    } else if (boast == 11) {
        TE_T;
        SPAWN_BOAST(BoastAmbushTradersKillAllGuards);
    } else if (boast == 12) {
        TE_T;
        SPAWN_BOAST(BoastAmbushTradersKillAllTraders);
    } else if (boast == 13) {
        TE_T;
        SPAWN_BOAST(BoastAmbushTradersKillNone);
    } else if (boast == 14) {
        TE_T;
        SPAWN_BOAST(BoastAmbushTradersUnassisted);
    } else if (boast == 15) {
        TE_T;
        SPAWN_BOAST(BoastBountyHuntTimeLimit);
    } else if (boast == 16) {
        TE_T;
        SPAWN_BOAST(BoastBountyHuntDecapitation);
    } else if (boast == 30) {
        TE_T;
        SPAWN_BOAST(BoastArenaShowNoMercy);
    } else if (boast == 31) {
        TE_T;
        SPAWN_BOAST(BoastArenaShowMercy);
    } else if (boast == 33) {
        TE_T;
        SPAWN_BOAST(BoastHangingTreeProtectAllGuards);
    } else if (boast == 32) {
        TE_T;
        SPAWN_BOAST(BoastHangingTreeProtectAllBandits);
    } else if (boast == 34) {
        TE_T;
        SPAWN_BOAST(BoastTCGDontKillAnyone);
    } else if (boast == 35) {
        TE_T;
        SPAWN_BOAST(BoastTCGTimeLimit);
    } else if (boast == 36) {
        TE_T;
        SPAWN_BOAST(BoastTCEKeepBanditFollowerAlive);
    } else if (boast == 37) {
        TE_T;
        SPAWN_BOAST(BoastTCETimeLimit);
    } else if (boast == 38) {
        TE_T;
        SPAWN_BOAST(BoastRansomVictimVictimNoDamage);
    } else if (boast == 40) {
        TE_T;
        SPAWN_BOAST(BoastRansomVictimSaveVictim);
    } else if (boast == 41) {
        TE_T;
        SPAWN_BOAST(BoastRansomVictimHaveVictimKilled);
    } else if (boast == 39) {
        TE_T;
        SPAWN_BOAST(BoastRansomVictimKidnappersKilled);
    } else if (boast == 42) {
        TE_T;
        SPAWN_BOAST(BoastMinionCampBriarNoDamage);
    } else if (boast == 43) {
        TE_T;
        SPAWN_BOAST(BoastFireHeartFreeAllPrisoners);
    } else if (boast == 44) {
        TE_T;
        SPAWN_BOAST(BoastFireHeartKillAllPrisoners);
    } else {
        TE_T;
    }
}