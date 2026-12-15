// CGameScriptInterface::SetQuestAsCompleted(const CCharString&, bool, bool, bool) const -- complete the quest through the quest manager singleton; when no
//   finish screen is shown and NGlobalConsole::GEnableRegionLockingSaveSystem is set, report the quest's finish screen as displayed; then Rest(1.0f)
// Leaf: ?SetQuestAsCompleted@CGameScriptInterface@@UBEXABVCCharString@@_N11@Z
// Name fix (PLAN3 S2_SQC): Ego_r.pdb / FableWin.pdb ?SetQuestAsCompleted@CGameScriptInterface@@UBEXABVCCharString@@_N11@Z (the virtual const script method,
//   CGameScriptInterface slot 288; was the __fastcall free stand-in ?CGameScriptInterface_SetQuestAsCompleted@@YIXPAVCGameScriptInterface@@HHDHH@Z, the same
//   bytes: `this` in ecx, four stack arguments, `ret 10h`). Callees under their PDB names: CQuestManager::SetQuestAsCompleted 0x004B1D30
//   (Ego_r / FableWin ?SetQuestAsCompleted@CQuestManager@@QAE_NABVCCharString@@_N11@Z; was the row-local CQuestMgr::Notify), CQuestManager::
//   OnQuestFinishScreenDisplayed 0x004B0160 (Ego_r / FableWin; was CQuestMgr::Reload), both on CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass
//   0x013B89FC, and the protected const CGameScriptInterface::Rest 0x006E71F0 (Ego_r / FableWin ?Rest@CGameScriptInterface@@IBEXM@Z, the landed self;
//   was the local CGameScriptInterface_Methods::SetQuestProgress). The define set is the sibling 0x00892FD0's plus COMPLETE_PASS26 (declares the
//   CQuestManager member, as the home 0x004B1D30) and ENDCUTFADE_CALLEES (declares Rest, as 0x0088E4F0).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_ENDCUTFADE_CALLEES
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_COMPLETE_PASS26
#define FABLE_RETAIL_CQUESTMANAGER_FINISHSCREEN
#include "engine/CGameScriptInterface.h"
#include "engine/CQuestManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
namespace NGlobalConsole { extern bool GEnableRegionLockingSaveSystem; }   // 0x01375741 ?GEnableRegionLockingSaveSystem@NGlobalConsole@@3_NA (Ego_r / FableWin / Ego_d publics; Codex p27 NAME_FIXES cross-reference); NF236: was char g_someFlag

void CGameScriptInterface::SetQuestAsCompleted(const CCharString& quest_name, bool show_screen, bool update_logbook, bool show_quest_complete_screen) const
{
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().SetQuestAsCompleted(quest_name, show_screen, update_logbook, show_quest_complete_screen);
    if (!show_screen && NGlobalConsole::GEnableRegionLockingSaveSystem)
        CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().OnQuestFinishScreenDisplayed(quest_name);
    Rest(1.0f);
}
