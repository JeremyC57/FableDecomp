// NScript::CHeroBoastsScript::BoastOrchardFarmNoArtefactsLost(CCharString) 0x00CE4410: the boast 17 watch thread (missing-code kit MC2_BOAST_1; new manifest row)
// Identity (proven, two sources): Ego_r.pdb and FableWin.pdb `?BoastOrchardFarmNoArtefactsLost@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z`;
//   CHeroBoastsScript::ControlNewBoast 0x00CE1C90 stores this address (0x00CE2088, the row's only reference) in the
//   CSpawnedFunc1<CHeroBoastsScript, CCharString> it builds for boast 17, next to the thread-name literal "BoastOrchardFarmNoArtefactsLost" 0x012C3B28.
//   reloc_bindings.tsv already binds that symbol at 0x00CE4410 from 0x00CE1C90 (no table change).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CCharString 0x0099EAE0, CCharString(const char*, long) 0x0099EBF0;
//   CGameScriptInterfaceBase (vtable 0x01260F0C) slots 7 NewScriptFrame (+0x1C); 28 MsgOnQuestCompletedBeforeScreenShown (+0x70); 29 MsgOnQuestFailedBeforeScreenShown (+0x74); 40 MsgIsGameInfoClickedPast (+0xA0); 115 DisplayGameInfo (+0x1CC); 305 SetBoastAsFailed (+0x4C4); 306 SetBoastAsCompleted (+0x4C8).
//   Literals TEXT_QST_BOAST_STATE_FAILED_NOCRATESSTOLEN, TEXT_QST_BOAST_STATE_SUCCESS_NOCRATESSTOLEN.
// Layout: retail NScript headers (FABLE_RETAIL_NSCRIPT: CLevelScriptBase<CQ_SunnyvaleMasterData> = CScriptBase 0x40, Game +0x40,
//   MasterScriptData +0x44); the shared engine/CQ_SunnyvaleMasterData.h (Ego_r TPI 0x11e3a) gives OFBRCratesStolen, OFBR_NoCratesWereStolen.
// Shape: the sibling boast threads' rotated watch loop (landed 0x00CE5050 BoastBreakSiegeNoAssistance); every report is guarded by
//   a fresh IsActiveThreadTerminating() and the by-value quest name is destroyed on each exit.
// Leaf: ?BoastOrchardFarmNoArtefactsLost@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"

namespace NScript {

enum { BOAST_ORCHARD_FARM_NO_ARTEFACTS_LOST = 17 };

class CHeroBoastsScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    void BoastOrchardFarmNoArtefactsLost(CCharString questName);
};

void CHeroBoastsScript::BoastOrchardFarmNoArtefactsLost(CCharString questName)
{
    while (!IsActiveThreadTerminating()) {
        if (MasterScriptData->OFBRCratesStolen) {
            if (IsActiveThreadTerminating())
                return;
            Game->DisplayGameInfo("TEXT_QST_BOAST_STATE_FAILED_NOCRATESSTOLEN");
            while (!Game->MsgIsGameInfoClickedPast()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            Game->SetBoastAsFailed(BOAST_ORCHARD_FARM_NO_ARTEFACTS_LOST, questName);
            return;
        }
        if (MasterScriptData->OFBR_NoCratesWereStolen) {
            if (IsActiveThreadTerminating())
                return;
            Game->DisplayGameInfo("TEXT_QST_BOAST_STATE_SUCCESS_NOCRATESSTOLEN");
            while (!Game->MsgIsGameInfoClickedPast()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            MasterScriptData->OFBR_NoCratesWereStolen = false;
            Game->SetBoastAsCompleted(BOAST_ORCHARD_FARM_NO_ARTEFACTS_LOST, questName);
            return;
        }
        if (Game->MsgOnQuestFailedBeforeScreenShown(questName)) {
            if (IsActiveThreadTerminating())
                return;
            Game->SetBoastAsFailed(BOAST_ORCHARD_FARM_NO_ARTEFACTS_LOST, questName);
            return;
        }
        if (Game->MsgOnQuestCompletedBeforeScreenShown(questName)) {
            if (IsActiveThreadTerminating())
                return;
            Game->SetBoastAsCompleted(BOAST_ORCHARD_FARM_NO_ARTEFACTS_LOST, questName);
            return;
        }
        Game->NewScriptFrame();
    }
}
}   // namespace NScript
