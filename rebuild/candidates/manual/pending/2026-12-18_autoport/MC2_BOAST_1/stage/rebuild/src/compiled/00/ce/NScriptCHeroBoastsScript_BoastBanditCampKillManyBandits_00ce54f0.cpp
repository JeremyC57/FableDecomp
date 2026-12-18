// NScript::CHeroBoastsScript::BoastBanditCampKillManyBandits(CCharString) 0x00CE54F0: the boast 27 watch thread (missing-code kit MC2_BOAST_1; new manifest row)
// Identity (proven, two sources): Ego_r.pdb and FableWin.pdb `?BoastBanditCampKillManyBandits@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z`;
//   CHeroBoastsScript::ControlNewBoast 0x00CE1C90 stores this address (0x00CE2ABE, the row's only reference) in the
//   CSpawnedFunc1<CHeroBoastsScript, CCharString> it builds for boast 27, next to the thread-name literal "BoastBanditCampKillManyBandits" 0x012C3994.
//   reloc_bindings.tsv already binds that symbol at 0x00CE54F0 from 0x00CE1C90 (no table change).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CCharString 0x0099EAE0, CCharString(const char*, long) 0x0099EBF0;
//   CGameScriptInterfaceBase (vtable 0x01260F0C) slots 7 NewScriptFrame (+0x1C); 28 MsgOnQuestCompletedBeforeScreenShown (+0x70); 29 MsgOnQuestFailedBeforeScreenShown (+0x74); 40 MsgIsGameInfoClickedPast (+0xA0); 115 DisplayGameInfo (+0x1CC); 305 SetBoastAsFailed (+0x4C4); 306 SetBoastAsCompleted (+0x4C8).
//   Literal TEXT_QST_BOAST_STATE_SUCCESS_KILLMANYBANDITS.
// Layout: retail NScript headers (FABLE_RETAIL_NSCRIPT: CLevelScriptBase<CQ_SunnyvaleMasterData> = CScriptBase 0x40, Game +0x40,
//   MasterScriptData +0x44); the shared engine/CQ_SunnyvaleMasterData.h (Ego_r TPI 0x11e3a) gives BanditCampKillManyBandits.
// Shape: the sibling boast threads' rotated watch loop (landed 0x00CE5050 BoastBreakSiegeNoAssistance); every report is guarded by
//   a fresh IsActiveThreadTerminating() and the by-value quest name is destroyed on each exit.
// Leaf: ?BoastBanditCampKillManyBandits@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"

namespace NScript {

enum { BOAST_BANDIT_CAMP_KILL_MANY_BANDITS = 27 };

class CHeroBoastsScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    void BoastBanditCampKillManyBandits(CCharString questName);
};

void CHeroBoastsScript::BoastBanditCampKillManyBandits(CCharString questName)
{
    while (!IsActiveThreadTerminating()) {
        if (MasterScriptData->BanditCampKillManyBandits) {
            if (IsActiveThreadTerminating())
                return;
            Game->DisplayGameInfo("TEXT_QST_BOAST_STATE_SUCCESS_KILLMANYBANDITS");
            while (!Game->MsgIsGameInfoClickedPast()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            Game->SetBoastAsCompleted(BOAST_BANDIT_CAMP_KILL_MANY_BANDITS, questName);
            return;
        }
        if (Game->MsgOnQuestFailedBeforeScreenShown(questName) || Game->MsgOnQuestCompletedBeforeScreenShown(questName)) {
            if (IsActiveThreadTerminating())
                return;
            Game->SetBoastAsFailed(BOAST_BANDIT_CAMP_KILL_MANY_BANDITS, questName);
            return;
        }
        Game->NewScriptFrame();
    }
}
}   // namespace NScript
