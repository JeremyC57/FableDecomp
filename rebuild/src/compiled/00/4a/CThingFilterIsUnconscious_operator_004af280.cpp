// CQuestManager::IsQuestFailed(const CCharString& quest_name) const -- always false in retail: this build tracks no failed-quest state
// Leaf: ?IsQuestFailed@CQuestManager@@QBE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AF280: `xor al,al ; ret 4` (the name is not read).
// Name evidence: Ego_r.pdb 0x004B4600 + FableWin.pdb 0x01C53A50 ?IsQuestFailed@CQuestManager@@QBE_NABVCCharString@@@Z; the landed caller
//   0x00892F70 CGameScriptInterface::IsQuestFailed binds this spelling at 0x004AF280 (reloc_bindings.tsv). Was the stand-in fn_operator
//   (a byte-identical label shared with CThingFilter_IsUnconscious::operator() 0x006A73E0).
// Class: engine/CQuestManager.h opt-in FABLE_RETAIL_CQUESTMANAGER_ISQUESTFAILED (declaration only) on the retail branch FABLE_RETAIL_CQUESTMANAGER.
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ISQUESTFAILED
#include "fable_string.h"
#include "engine/CQuestManager.h"

bool CQuestManager::IsQuestFailed(const CCharString& quest_name) const
{
    return false;
}
