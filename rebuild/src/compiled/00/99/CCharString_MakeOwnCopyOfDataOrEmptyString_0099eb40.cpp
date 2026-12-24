// CCharString::MakeOwnCopyOfDataOrEmptyString() -- copy-on-write for a shared block (clone the text, drop the old reference); an unassigned string gets a fresh empty block with a ' ' fill for its reserve
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099EB40, 176 bytes incl. padding (plain `ret`).
// Callees: operator new @ 0x00BFEA1A (17-byte block, null-checked), CBasicString<char>::CBasicString(const char*) @ 0x009A0590,
//          CBasicString<char>::SetString(unsigned long length, char fill) @ 0x009A0390 (as in the CCharString::LoadFromFile
//          oracle 0x0099F2E0), CCharString::UnassignString @ 0x0099E9B0.
// Layout: the landed CCharString block model (Ego_r.pdb): CBasicString<char> {PData +0, StringLength +4, DataLength:31 +8
//          (bit 31 untouched), UseFastExtend:1 +0xc} then NoRefs +0xd.
// Shape: the shared-block arm is the landed MakeOwnCopyOfData 0x0099EAF0 body; the empty arm inlines the block's
//          (length, fill) constructor (zero words, bitfield read/modify/write, then SetString(0, ' ')),
//          NoRefs = 1 after it; both arms publish the (possibly null) block last.
// Leaf: ?MakeOwnCopyOfDataOrEmptyString@CCharString@@IAEXXZ
// Flags: /d2inlS49
// Inline-budget: /d2inlS49 -- the empty arm: retail expands the (length, fill) constructor of CCharStringData and, inside it, the one of
//   CBasicString<char>, down to the call of SetString. Without the flag the first stays a call (113 bytes against 169). Equal for S49 to S79,
//   different for S40 to S48 and S80; /d2inlT is equal only in separate places (50 to 52, 76 to 120). Eleven other shapes in plain C++ give
//   no split either. The number is no evidence for retail's own setting.
// Naming (NF129, 2026-11-20, q3967): Ego_r.pdb 0x00AFA4D0 + FableWin.pdb 0x02F62460 spell it protected (IAE), as the landed callers
//   0x0099F3B0 Append / 0x0099F3D0 bind it. Class and constructors: fable_string.h.
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_RESERVE_BODY
#define FABLE_RETAIL_CBASICSTRING_FILL
#include "fable_string.h"

void CCharString::MakeOwnCopyOfDataOrEmptyString()
{
    CCharStringData* data = PStringData;
    if (data != 0) {
        if (data->NoRefs > 1) {
            const char* text = data->Data.PeekData();
            CCharStringData* copy = new CCharStringData(text);
            UnassignString();
            PStringData = copy;
        }
    } else {
        PStringData = new CCharStringData(0L, ' ');
    }
}