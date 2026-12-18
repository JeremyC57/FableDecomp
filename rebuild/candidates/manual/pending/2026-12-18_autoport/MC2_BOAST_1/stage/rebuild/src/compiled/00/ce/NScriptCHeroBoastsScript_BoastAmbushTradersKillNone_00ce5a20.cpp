// NScript::CHeroBoastsScript::BoastAmbushTradersKillNone(CCharString) 0x00CE5A20: the boast 13 watch thread (missing-code kit MC2_BOAST_1; new manifest row)
// Identity (proven, two sources): Ego_r.pdb and FableWin.pdb `?BoastAmbushTradersKillNone@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z`;
//   CHeroBoastsScript::ControlNewBoast 0x00CE1C90 stores this address (0x00CE2EBA, the row's only reference) in the
//   CSpawnedFunc1<CHeroBoastsScript, CCharString> it builds for boast 13, next to the thread-name literal "BoastAmbushTradersKillNone" 0x012C38F4.
//   reloc_bindings.tsv already binds that symbol at 0x00CE5A20 from 0x00CE1C90 (no table change).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CCharString 0x0099EAE0, CCharString(const char*, long) 0x0099EBF0;
//   CGameScriptInterfaceBase (vtable 0x01260F0C) slots 7 NewScriptFrame (+0x1C); 28 MsgOnQuestCompletedBeforeScreenShown (+0x70); 40 MsgIsGameInfoClickedPast (+0xA0); 115 DisplayGameInfo (+0x1CC); 305 SetBoastAsFailed (+0x4C4); 306 SetBoastAsCompleted (+0x4C8).
//   Literal TEXT_QST_BOAST_STATE_FAILED_KILLNOONE.
// Layout: retail NScript headers (FABLE_RETAIL_NSCRIPT: CLevelScriptBase<CQ_SunnyvaleMasterData> = CScriptBase 0x40, Game +0x40,
//   MasterScriptData +0x44); the shared engine/CQ_SunnyvaleMasterData.h (Ego_r TPI 0x11e3a) gives AmbushTradersKillCount, AmbushTradersSpyDead.
// Shape: the sibling boast threads' rotated watch loop (landed 0x00CE5050 BoastBreakSiegeNoAssistance); every report is guarded by
//   a fresh IsActiveThreadTerminating() and the by-value quest name is destroyed on each exit.
// Leaf: ?BoastAmbushTradersKillNone@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"

namespace NScript {

enum { BOAST_AMBUSH_TRADERS_KILL_NONE = 13 };

class CHeroBoastsScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    void BoastAmbushTradersKillNone(CCharString questName);
};

void CHeroBoastsScript::BoastAmbushTradersKillNone(CCharString questName)
{
    while (!IsActiveThreadTerminating()) {
        if (Game->MsgOnQuestCompletedBeforeScreenShown(questName) && MasterScriptData->AmbushTradersKillCount == 0) {
            if (IsActiveThreadTerminating())
                return;
            Game->SetBoastAsCompleted(BOAST_AMBUSH_TRADERS_KILL_NONE, questName);
            return;
        }
        if (MasterScriptData->AmbushTradersKillCount > 0) {
            if (IsActiveThreadTerminating())
                return;
            if (!MasterScriptData->AmbushTradersSpyDead) {
                if (IsActiveThreadTerminating())
                    return;
                Game->DisplayGameInfo("TEXT_QST_BOAST_STATE_FAILED_KILLNOONE");
                while (!Game->MsgIsGameInfoClickedPast()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            }
            Game->SetBoastAsFailed(BOAST_AMBUSH_TRADERS_KILL_NONE, questName);
            return;
        }
        Game->NewScriptFrame();
    }
}
}   // namespace NScript
