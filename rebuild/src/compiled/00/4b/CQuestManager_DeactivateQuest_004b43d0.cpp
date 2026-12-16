// CQuestManager::DeactivateQuest(const CCharString& questName, unsigned long reason) -- find the active quest with this name and deactivate it through the counted-pointer overload
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B43D0, length 118 bytes (`ret 8`).
// Callees: Compare(const char*, const char*) @ 0x00411570 (`__fastcall`, the inlined CCharString ==),
// CQuestManager::DeactivateQuest(CCountedPointer<CActiveQuest>, unsigned long) @ 0x004B3A20.
// Layout: ActiveQuests (list<CCountedPointer<CActiveQuest>>, head pointer) at +0x38 (PDB +0x44); node {next, prev,
// CCountedPointer {Data +8, Info +0xc}}; retail CActiveQuest QuestName +0x30; CCPPointerInfo's count at +0.
// Shape: the landed AddQuestRegion (0x004B3900) search -- head in ebx, the key's string block loaded once inside the
// non-empty guard, do/while walk; the found branch passes the node's counted pointer BY VALUE (its user copy
// constructor builds it in the argument area: `sub esp,8 ; mov eax,esp`, `inc dword ptr [esi]`) and returns. The
// quest object is a named local (inline member reads keep it in ecx and shift the compare registers).
// Leaf: ?DeactivateQuest@CQuestManager@@QAEXABVCCharString@@K@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members m_count->RefCount are the header CCPPointerInfo's (same offsets).
// S1_QM2 (N3 S1 round 5, the CQuestManager header round): the row is ported onto engine/CQuestManager.h. The private overload it
//   calls binds the Ego_r.pdb + FableWin.pdb ?DeactivateQuest@CQuestManager@@AAEXV?$CCountedPointer@VCActiveQuest@CQuestManager@@@@K@Z
//   (CActiveQuest nested in CQuestManager, `V` key; private `A`), the spelling its landed self 0x004B3A20 defines: the header's typed
//   ActiveQuests list (+0x38, FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE, which also makes the manager a friend of the record for QuestName
//   +0x30), the private overload (the add-only opt-in FABLE_RETAIL_CQUESTMANAGER_DEACTIVATEQUEST_PRIVATE) and the public one (FABLE_RETAIL_CQUESTMANAGER_FAILQUEST). Were the
//   stand-ins a global struct CActiveQuest, a hand-made list node, a local CQuestManager and a local CCharString with its equality.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_DEACTIVATEQUEST_PRIVATE
#define FABLE_RETAIL_CQUESTMANAGER_FAILQUEST
#include "fable_string.h"
#include "engine/CQuestManager.h"

void CQuestManager::DeactivateQuest(const CCharString& quest_name, unsigned long reason)
{
    for (std::list<CCountedPointer<CActiveQuest> >::iterator it = ActiveQuests.begin(); it != ActiveQuests.end(); ++it) {
        CActiveQuest* quest = it->Data;
        if (quest->QuestName == quest_name) {
            DeactivateQuest(*it, reason);
            return;
        }
    }
}
