// Leaf: ?GetAvailableQuestCardDefNameFromScriptName@CQuestManager@@QBEABVCCharString@@ABV2@@Z
// CQuestManager::GetAvailableQuestCardDefNameFromScriptName(const CCharString&) const -- the definition name of the available quest card whose script name equals the given one, or the shared empty string
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AF670, length 84 bytes.
// Callees: Compare(const char*, const char*) @ 0x00411570 (`__fastcall`, the inlined CCharString ==); the empty
// string returned on a miss lives at 0x013BD804 (as in the landed GetRegisteredQuestFromIndex @ 0x004AF3C0).
// Layout: AvailableQuestCardTypes (list<CQuestCard>, one head pointer in the shipped build) at +0x58 (PDB +0x7c);
// the node is {next, prev, CQuestCard {DefName +8, ScriptName +0xc, Replayable +0x10, FeatIndex +0x14}}.
// Shape: the head is held in ebx (a named local); the key's string block is loaded once AFTER the empty test and
// kept in esi across the Compare calls: a local initialised inside the `first != head` guard of a do/while (a
// local declared before the loop is scheduled above the test; a read inside the loop is re-done per iteration);
// the node's name on the left of the compare (`cmp eax,esi`), `neg ; sbb ; inc` for `Compare == 0`;
// the found exit returns `&node->DefName` (`lea eax,[edi+8]`).
#include "fable_compiler.h"
// LF8 (link-first, Compare_00411570 family B): the local CCharStringData / CCharString model, the SameText helper and the made-up
//   declaration `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the
//   inlined CCharString::operator== calls ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body stays visible
//   through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY as a pick-any copy identical to the home (with it VC7.1 keeps the key block in esi
//   across the calls, as retail does).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_NULLSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"


struct CQuestCard {
    CCharString DefName;                       // +0x00
    CCharString ScriptName;                    // +0x04
    bool        Replayable;                    // +0x08
    long        FeatIndex;                     // +0x0c
};

struct CQuestCardNode {
    CQuestCardNode* next;
    CQuestCardNode* prev;
    CQuestCard      value;                     // +0x08
};

class CQuestManager { public:
    unsigned char   _pad_0x00[0x58];
    CQuestCardNode* AvailableQuestCardTypes;   // +0x58 list<CQuestCard> (head node)
    const CCharString& GetAvailableQuestCardDefNameFromScriptName(const CCharString& scriptName) const;
};

const CCharString& CQuestManager::GetAvailableQuestCardDefNameFromScriptName(const CCharString& scriptName) const
{
    CQuestCardNode* head = AvailableQuestCardTypes;
    CQuestCardNode* node = head->next;
    if (node != head) {
        do {
            if (node->value.ScriptName == scriptName)
                return node->value.DefName;
            node = node->next;
        } while (node != head);
    }
    return CCharString::NullString;
}