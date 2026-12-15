// CGameScriptInterface::ActivateMultipleQuestsWithoutLoadingResources(const CArray<CCharString>& quest_names) const -- activate the named quests through the quest manager singleton (without loading their resources)
// Leaf: ?ActivateMultipleQuestsWithoutLoadingResources@CGameScriptInterface@@UBEXABV?$CArray@VCCharString@@@@@Z
// Name fix (PLAN3 S2_QM): Ego_r.pdb / FableWin.pdb ?ActivateMultipleQuestsWithoutLoadingResources@CGameScriptInterface@@UBEXABV?$CArray@VCCharString@@@@@Z (the virtual const script method, CGameScriptInterface slot 279; was the
//   __stdcall free stand-in ?CGameScriptInterface_ActivateMultipleQuestsWithoutLoadingResources@@YG..: the same bytes, `this` is unused and the one argument is at [esp+4], `ret 4`).
//   The callee is Ego_r 0x004B9B70 / FableWin ?ActivateMultipleQuests@CQuestManager@@QAE_NABV?$CArray@VCCharString@@@@_N1@Z = retail 0x004B4260 (was the
//   row-local CQuestMgr::Activate), through the PDB singleton CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get() (0x013B89FC PClass).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#include "engine/CGameScriptInterface.h"
#include "engine/CQuestManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

void CGameScriptInterface::ActivateMultipleQuestsWithoutLoadingResources(const CArray<CCharString>& quest_names) const
{
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().ActivateMultipleQuests(quest_names, true, false);
}
