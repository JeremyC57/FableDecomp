// NScript::CQ_HangingTreeEvilScript::WatchForMissionEnd() -- every script frame: once the mission timer has run out (and the mission
//   has neither succeeded nor been interrupted at the execution), yield, pause a second, record the time-up failure reason and fail the
//   mission unless the hero is in the HeroDualArea level
// Leaf: ?WatchForMissionEnd@CQ_HangingTreeEvilScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D6C3A0, 246 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForMissionEnd@CQ_HangingTreeEvilScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CCharString::operator=(const char*) 0x0099EFE0, CCharString(const char*,
//   long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("TEXT_QST_029_FAILURE_TIME_UP" 0x012D233C, "HeroDualArea" 0x012D2300);
//   pDSTGame 0x0143E8F8 GetTimer (slot 90, the inline CTimer::GetTime); CGameScriptInterface NewScriptFrame (slot 7), IsLevelLoaded
//   (slot 11), Pause (slot 376) through Game +0x40.
// Inferred: the empty `if (CurrentBandits == 0)` arm (only its terminate check survives at 0x00D6C3B9) -- the statement it guarded is
//   not recoverable from the bytes.
// Layout (engine/CQ_HangingTreeEvilScript.h): MissionSucceeded +0x4c, MissionFailed +0x4d, ExecutionerInterrupted +0x56,
//   ReasonForFailing +0x5c, CurrentBandits +0x64, MissionTimer +0xa4.
// Model: engine/CQ_HangingTreeEvilScript.h, add-only opt-in FABLE_RETAIL_CQ_HANGINGTREEEVIL_WATCHFORMISSIONEND (declaration).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HANGINGTREEEVIL_WATCHFORMISSIONEND
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_HangingTreeEvilScript.h"
#include "engine/CGameScriptInterface.h"

extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
// Retail expands the timer read at this row's site: defined inline after the include (engine/CTimer.h contract).
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }

void NScript::CQ_HangingTreeEvilScript::WatchForMissionEnd()
{
    while (!IsActiveThreadTerminating()) {
        if (CurrentBandits == 0) {
            if (IsActiveThreadTerminating())
                return;
        }
        if (MissionTimer.GetTime() <= 0 && !MissionSucceeded && !ExecutionerInterrupted) {
            if (IsActiveThreadTerminating())
                return;
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            Game->Pause(1.0f);
            ReasonForFailing = "TEXT_QST_029_FAILURE_TIME_UP";
            if (!Game->IsLevelLoaded("HeroDualArea")) {
                if (IsActiveThreadTerminating())
                    return;
                MissionFailed = true;
            }
        }
        Game->NewScriptFrame();
    }
}