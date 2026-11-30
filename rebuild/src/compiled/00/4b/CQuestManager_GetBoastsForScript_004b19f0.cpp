// Leaf: ?GetBoastsForScript@CQuestManager@@QBEXABVCCharString@@AAV?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@@Z
// CQuestManager::GetBoastsForScript(const CCharString& scriptName, list<CBoast>& boasts) const -- clear the out list, then fill it with copies of every offered boast that belongs to the script
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B19F0, length 141 bytes (`ret 8`).
// Label: the catalog name "CQuestManager::PopulateTreePane" is descriptive only; the body clears the output list
// and copies the matching boasts. The method name here is descriptive.
// Callees: list<CBoast>::clear @ 0x004B8C00 (catalog "CGuiControlTreePane::SortTreeRecursively", propagated),
// malloc @ 0x00BFEA0E (the node), CBoast::CBoast(const CBoast&) @ 0x004B73A0, Compare(const char*, const char*)
// @ 0x00411570 (`__fastcall`, the inlined CCharString equality).
// Layout: Boasts (list<CBoast>, head pointer) at +0x68 (PDB +0xa4), as in the landed RemoveAcceptedBoastsForScript
// 0x004B0030; node {next, prev, CBoast +8}, CBoast ScriptName at node +0x14; the node is 0x28 bytes.
// Shape: STLport push_back = insert(end(), x): end() read before the node is allocated, the previous node read
// once into a local (before the first link store), the placement copy
// null-checks the value address, then the four link stores; `this` lives in the `push ecx` frame word; the
// head is re-read for every end test and the name's string block every pass (Compare is only declared).
// NF556 (2026-11-30) probe: onto engine/CQuestManager.h and the shared STLport list<CQuestManager::CBoast>.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
#define FABLE_RETAIL_CQUESTMANAGER_BOASTUI
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CQuestManager.h"

void CQuestManager::GetBoastsForScript(const CCharString& script_name, std::list<CBoast>& boasts) const
{
    boasts.clear();
    for (std::list<CBoast>::const_iterator it = Boasts.begin(); it != Boasts.end(); ++it) {
        if (it->GetScriptName() == script_name)
            boasts.push_back(*it);
    }
}
