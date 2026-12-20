// CQuestManager::RemoveBoastsForScript(CCharString scriptName) -- erase every offered (not yet accepted) boast that belongs to this script
// Leaf: ?RemoveBoastsForScript@CQuestManager@@QAEXVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AFFA0, length 131 bytes (padded to 144), `ret 4`.
// Callees: Compare(const char*, const char*) @ 0x00411570 (`__fastcall`, the inlined CCharString equality),
// CWideString::~CWideString @ 0x0099B510 (Title, Text), CCharString::~CCharString @ 0x0099EAE0 (the boast's ScriptName and
// the by-value parameter), free @ 0x00BFEA14 (the list node).
// Label correction: the catalog calls this RemoveAcceptedBoastsForScript too; it walks Boasts (+0x68), so it is
// FableWin.pdb's ?RemoveBoastsForScript@CQuestManager@@QAEXVCCharString@@@Z; the AcceptedBoasts twin is 0x004B0030.
// Layout: Boasts (list<CBoast>) at +0x68 (PDB +0xa4); node {next, prev, CBoast +8} (landed AreAllBoastsProcessed
// 0x004AF9C0 model); CBoast's ScriptName at node +0x14, Text +0x18, Title +0x1c.
// Shape: `it = (match) ? erase(it) : next` as an if/else; STLport's inline erase unlinks, runs the implicit ~CBoast
// (Title, Text, ScriptName) and frees the node; the head is re-read for every end test. The parameter's string block
// stays in edi across the Compare call and is re-read only after an erase: that needs Compare's real body (landed
// 0x00411570) visible (FABLE_RETAIL_CBASICSTRING_COMPARE_BODY) so VC7.1 knows it writes no memory; with a bare
// declaration the block is re-read every pass.
extern "C" void __cdecl free(void* p);             // 0x00BFEA14
// LF8 (link-first, Compare_00411570 family B): the local CCharStringData / CCharString model, the SameString helper, the local CWideString model and the made-up same-TU strong stand-in
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the inlined
//   CCharString::operator== calls ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body
//   stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY as a pick-any copy identical to the home (with it VC7.1 knows the
//   call writes no memory and keeps the key's data block in a register across the calls, as retail does).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"
struct CBoast {                                    // CQuestManager::CBoast (PDB, 32 bytes)
    long        ID;                                // +0x00
    long        Cost;                              // +0x04
    long        Reward;                            // +0x08
    CCharString ScriptName;                        // +0x0c
    CWideString Text;                              // +0x10
    CWideString Title;                             // +0x14
    bool        Evil;                              // +0x18
    bool        Failed;                            // +0x19
    bool        Completed;                         // +0x1a
    long        GroupIndex;                        // +0x1c
};
struct CBoastNode {                                // STLport list node
    CBoastNode* next;
    CBoastNode* prev;
    CBoast      value;                             // +0x08
};
inline CBoastNode* Erase(CBoastNode* pos)          // STLport list::erase(iterator)
{
    CBoastNode* next = pos->next;
    CBoastNode* prev = pos->prev;
    prev->next = next;
    next->prev = prev;
    pos->value.~CBoast();
    free(pos);
    return next;
}
class CQuestManager { public:
    unsigned char _pad_0x00[0x68];
    CBoastNode*   Boasts;                          // +0x68 list<CBoast> (head node; PDB +0xa4)
    CBoastNode*   AcceptedBoasts;                  // +0x6c list<CBoast> (head node; PDB +0xb0)
    void RemoveBoastsForScript(CCharString scriptName);
};
void CQuestManager::RemoveBoastsForScript(CCharString scriptName)
{
    CBoastNode* node = Boasts->next;
    while (node != Boasts) {
        if (node->value.ScriptName == scriptName)
            node = Erase(node);
        else
            node = node->next;
    }
}