// Leaf: ??YCCharString@@QAEABV0@PBD@Z
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined this strongly out of line, so the includers that emit
//   the shared engine body (fable_string.h FABLE_RETAIL_CCHARSTRING_APPEND_CSTRING_BODY, the same statements; Codex pass 32 row
//   0x0099F600) gave LNK2005 in the /FORCE link. The row now includes that body and takes its address in an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Inferred: FableWin.pdb keeps this function in lib_char_string.obj and the retail address lies in the char-string block
//   (0x0099E9B0..0x009A0590), so retail may have defined it non-inline in that TU with its callers 0x0099F600 / 0x0099F7A0 as
//   TU-mates; one row per TU cannot express that, and the shared header carries it as an inline (Codex pass 32). Object mode revisits it.
#define FABLE_RETAIL_CCHARSTRING_APPEND_CSTRING_BODY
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
#include "fable_string.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared CCharString::operator+=(const char*) so this object emits it out
// of line as a pick-any COMDAT (retail 0x0099F100 is that out-of-line copy). Internal to this TU; never called.
const CCharString& (CCharString::* ReferenceAppendText())(const char*)
{
    return &CCharString::operator+=;
}
}
