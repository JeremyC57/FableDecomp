// CCharStringData::CCharStringData(const char* string, long length) -- a string block of the first `length` characters with one reference
// Leaf: ??0CCharStringData@@QAE@PBDJ@Z
// Name: FableWin.pdb 0x02F64E70. Retail: Fable.exe @ 0x009A07F0, 66 bytes. Callee: CBasicString<char>::SetString(const char*, unsigned long)
//   @ 0x009A0300; the CBasicString<char> constructor (0x009A05E0) is expanded, then NoRefs (+0xd) = 1.
// Home: the header has the body inline, because retail expands it in 0x0099EA60 (CCharString::AllocStringData); this is its COMDAT copy.
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include <new>
#include "fable_string.h"

namespace {
// Fidelity: scaffolding, not retail. Makes the compiler write the inline constructor out. Internal to this TU, never called.
void EmitConstructor(void* where, const char* string, long length) { new (where) CCharStringData(string, length); }
}
