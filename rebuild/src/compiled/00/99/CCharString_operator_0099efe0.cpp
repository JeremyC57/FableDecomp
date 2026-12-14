// CCharString::operator=(const char*) -- release the current block, then (for a non-empty text) allocate
// a fresh 17-byte block initialised from the text with one owner.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099EFE0, length 81 bytes.
// Callees: CCharString::UnassignString @ 0x0099E9B0, operator new @ 0x00BFEA1A (null-checked),
// CBasicString<char>::CBasicString(const char*) @ 0x009A0590. A failed allocation stores a null block.
// CCharString model (Ego_r.pdb layout, byte-exact with retail): a 4-byte handle on a 17-byte shared
// block. CBasicString<char> is {PData +0, StringLength +4, DataLength:31 +8, UseFastExtend:1 +0xc}
// (13 bytes, packed) and CCharStringData appends the reference count NoRefs at +0xd.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007542b0/respell/0099efe0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??4CCharString@@QAEABV0@PBD@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"
const CCharString& CCharString::operator=(const char* text)
{
    if (PStringData) UnassignString();
    if (text && *text) PStringData = new CCharStringData(text);
    return *this;
}
