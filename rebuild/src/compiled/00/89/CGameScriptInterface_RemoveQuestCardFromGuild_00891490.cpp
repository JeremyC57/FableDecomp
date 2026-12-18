// CGameScriptInterface::RemoveQuestCardFromGuild @ 00891490
// Name fix (agentNF7 2026-11-10): 0x013B89FC bound as the PDB's CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass through the shared engine/CTBaseSingletonNoDefaultAlloc.h (was a private stand-in global).
//
// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?RemoveQuestCardFromGuild@CGameScriptInterface@@UBEXABVCCharString@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_AVAILABLEQUESTCARDTYPES
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CQuestManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

void CGameScriptInterface::RemoveQuestCardFromGuild(const CCharString& quest_card_name) const
{
    CCharString def_name = CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().GetAvailableQuestCardDefNameFromScriptName(quest_card_name);
    if (def_name != "")
        CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().RemoveAvailableQuestCardType(def_name);
}
