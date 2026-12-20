// Leaf: ?HasMessage@CTCCameraPointScriptedSpline@@QAE_NABVCCharString@@@Z
// CTCCameraPointScriptedSpline::HasMessage(const CCharString& message) -- look the message up in MyMessages; when it is there, erase it and return true
//
// Retail 0x0075D2B0, 110 bytes (`ret 4`). Callees: Compare(const char*, const char*) @ 0x00411570
// (`__fastcall`, the inlined CCharString equality), CCharString::~CCharString @ 0x0099EAE0, free
// @ 0x00BFEA14 (the list node).
// Layout: MyMessages (STLport list<CCharString>, head node pointer) at +0x98 (PDB +0x9c less the
// 4 bytes of the narrower retail KeyCameras vector); node {next, prev, CCharString +8}.
// Shape: the inlined CCharString operator== (same block -> equal; both non-null with equal length
// -> Compare == 0) written as `Compare(...) ? false : true` gives the 8-bit `neg ; sbb al,al ;
// inc al`. The message's string block stays in edi across the Compare call: Compare's real body
// (landed 0x00411570) is visible through the fable_string.h body opt-in so VC7.1 knows it writes no
// memory. The hit erases the node with STLport's inline erase (unlink, ~CCharString, free).
extern "C" void __cdecl free(void* p);             // 0x00BFEA14

// Rule 3 (b) home change (LF7, 2026-12-20): the local CCharString / CCharStringData model and the same-TU stand-in
//   ?Compare_00411570@@YIJPBD0@Z are replaced by the shared fable_string.h (FABLE_RETAIL_CCHARSTRING) with the guarded
//   body opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 form): the call binds the PDB name
//   ?Compare@?$CBasicString@D@@KIJPBD0@Z (home 0x00411570), and the in-class body VC7.1 sees (so it knows the call writes
//   no memory) becomes a pick-any copy identical to the home.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"

struct CMessageNode {                              // STLport list<CCharString> node
    CMessageNode* next;
    CMessageNode* prev;
    CCharString   value;                           // +0x08
};

inline void Erase(CMessageNode* pos)               // STLport list::erase(iterator)
{
    CMessageNode* next = pos->next;
    CMessageNode* prev = pos->prev;
    prev->next = next;
    next->prev = prev;
    pos->value.~CCharString();
    free(pos);
}

class CTCCameraPointScriptedSpline { public:
    unsigned char _pad00[0x98];
    CMessageNode* MyMessages;                      // +0x98 list<CCharString> (head node; PDB +0x9c)
    bool HasMessage(const CCharString& message);
};

bool CTCCameraPointScriptedSpline::HasMessage(const CCharString& message)
{
    for (CMessageNode* node = MyMessages->next; node != MyMessages; node = node->next)
    {
        if (node->value == message)
        {
            Erase(node);
            return true;
        }
    }
    return false;
}