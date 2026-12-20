// Leaf: ?AddQuestRegion@CQuestManager@@QAEXABVCCharString@@PBVCRegion@@@Z
// CQuestManager::AddQuestRegion(const CCharString&, const CRegion*) -- find the active quest with the given name and add the region to it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B3900, length 95 bytes.
// Callees: Compare(const char*, const char*) @ 0x00411570 (`__fastcall`, the inlined CCharString ==),
// CQuestManager::CActiveQuest::AddPRegion(const CRegion*) @ 0x004B3860 (manifest "AddRegionToQuestArray").
// Identity: FableWin.pdb ?AddQuestRegion@CQuestManager@@QAEXABVCCharString@@PBVCRegion@@@Z (`ret 8`).
// Layout: ActiveQuests (list<CCountedPointer<CActiveQuest>>, one head pointer) at +0x38 (PDB +0x44); the node holds
// the counted pointer's object at +8. Retail CActiveQuest (PDB 56 bytes, its Regions vector 12 bytes here):
// ID +0, PScriptInfo +4, PScript +8, Regions +0x10, ..., PScriptData +0x28, QuestName +0x30.
// Shape: the GetAvailableQuestCardDefNameFromScriptName (0x004AF670) search: head in ebp, the key's string block
// loaded once inside the non-empty guard (esi), the quest object in ebx, the do/while walk; the found branch
// calls AddPRegion on the quest and returns through its own epilogue.
#include "fable_compiler.h"
class CRegion;
// LF8 (link-first, Compare_00411570 family B): the local CCharStringData / CCharString model and the made-up declaration
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the inlined
//   CCharString::operator== calls ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body
//   stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY as a pick-any copy identical to the home (with it VC7.1 knows the
//   call writes no memory and keeps the key's data block in a register across the calls, as retail does).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"

struct CActiveQuestNode; class CQuestManager { public: struct CActiveQuest; unsigned char _pad_0x00[0x38]; CActiveQuestNode* ActiveQuests; void AddQuestRegion(const CCharString& questName, const CRegion* region); }; struct CQuestManager::CActiveQuest {   // NF334: the PDB nested CQuestManager::CActiveQuest (NF300 Q2); CQuestManager (ActiveQuests +0x38, the head node) moved up from below
    unsigned char _pad_0x00[0x30];
    CCharString   QuestName;                       // +0x30
    void AddPRegion(const CRegion* region);        // 0x004B3860
};

struct CActiveQuestNode {                          // list node: next, prev, CCountedPointer<CActiveQuest> {Data, Info}
    CActiveQuestNode* next;
    CActiveQuestNode* prev;
    CQuestManager::CActiveQuest* quest;                       // +0x08
    void*             questInfo;                   // +0x0c
};

// (class CQuestManager: declared above CActiveQuest, NF334)
    //
    //                // +0x38 (head node)
    //
//

void CQuestManager::AddQuestRegion(const CCharString& questName, const CRegion* region)
{
    CActiveQuestNode* head = ActiveQuests;
    CActiveQuestNode* node = head->next;
    if (node != head) {
        do {
            CActiveQuest* quest = node->quest;
            if (quest->QuestName == questName) {
                quest->AddPRegion(region);
                return;
            }
            node = node->next;
        } while (node != head);
    }
}