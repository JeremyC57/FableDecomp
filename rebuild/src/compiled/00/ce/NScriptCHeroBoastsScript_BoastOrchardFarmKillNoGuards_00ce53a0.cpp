// NScript::CHeroBoastsScript::BoastOrchardFarmKillNoGuards(CCharString) 0x00CE53A0: the boast 19 watch thread (missing-code kit MC2_BOAST_1; new manifest row)
// Identity (proven, two sources): Ego_r.pdb and FableWin.pdb `?BoastOrchardFarmKillNoGuards@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z`;
//   CHeroBoastsScript::ControlNewBoast 0x00CE1C90 stores this address (0x00CE2798, the row's only reference) in the
//   CSpawnedFunc1<CHeroBoastsScript, CCharString> it builds for boast 19, next to the thread-name literal "BoastOrchardFarmKillNoGuards" 0x012C3A0C.
//   reloc_bindings.tsv already binds that symbol at 0x00CE53A0 from 0x00CE1C90 (no table change).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CCharString 0x0099EAE0, CCharString(const char*, long) 0x0099EBF0;
//   CGameScriptInterfaceBase (vtable 0x01260F0C) slots 7 NewScriptFrame (+0x1C); 28 MsgOnQuestCompletedBeforeScreenShown (+0x70); 29 MsgOnQuestFailedBeforeScreenShown (+0x74); 40 MsgIsGameInfoClickedPast (+0xA0); 115 DisplayGameInfo (+0x1CC); 305 SetBoastAsFailed (+0x4C4); 306 SetBoastAsCompleted (+0x4C8).
//   Literal TEXT_QST_BOAST_STATE_FAILED_PROTECTGUARDS.
// Layout: retail NScript headers (FABLE_RETAIL_NSCRIPT: CLevelScriptBase<CQ_SunnyvaleMasterData> = CScriptBase 0x40, Game +0x40,
//   MasterScriptData +0x44); the shared engine/CQ_SunnyvaleMasterData.h (Ego_r TPI 0x11e3a) gives OrchardFarmGuardKilled.
// Shape: the sibling boast threads' rotated watch loop (landed 0x00CE5050 BoastBreakSiegeNoAssistance); every report is guarded by
//   a fresh IsActiveThreadTerminating() and the by-value quest name is destroyed on each exit.
// Leaf: ?BoastOrchardFarmKillNoGuards@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"

namespace NScript {

enum { BOAST_ORCHARD_FARM_KILL_NO_GUARDS = 19 };

class CHeroBoastsScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    void BoastOrchardFarmKillNoGuards(CCharString questName);
};

void CHeroBoastsScript::BoastOrchardFarmKillNoGuards(CCharString questName)
{
    while (!IsActiveThreadTerminating()) {
        if (Game->MsgOnQuestFailedBeforeScreenShown(questName) || MasterScriptData->OrchardFarmGuardKilled) {
            if (IsActiveThreadTerminating())
                return;
            if (!Game->MsgOnQuestFailedBeforeScreenShown(questName)) {
                if (IsActiveThreadTerminating())
                    return;
                Game->DisplayGameInfo("TEXT_QST_BOAST_STATE_FAILED_PROTECTGUARDS");
                while (!Game->MsgIsGameInfoClickedPast()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            }
            Game->SetBoastAsFailed(BOAST_ORCHARD_FARM_KILL_NO_GUARDS, questName);
            return;
        }
        if (Game->MsgOnQuestCompletedBeforeScreenShown(questName) && !MasterScriptData->OrchardFarmGuardKilled) {
            if (IsActiveThreadTerminating())
                return;
            Game->SetBoastAsCompleted(BOAST_ORCHARD_FARM_KILL_NO_GUARDS, questName);
            return;
        }
        Game->NewScriptFrame();
    }
}
}   // namespace NScript
