// CCharString::operator+=(char) -- append one character (copy-on-write; an empty string becomes a 1-char string)
// Leaf: ??YCCharString@@QAEABV0@D@Z
// Retail: Fable.exe @ 0x0099F180, 104 bytes (+int3). PDB ??YCCharString@@QAEABV0@D@Z
// LABEL CORRECTION: the manifest files this as CWideString "operator+=(wchar_t)"; the body is CCharString's: it calls
// CCharString::MakeOwnCopyOfData 0x0099EAF0, allocates the 17-byte CCharStringData (0x11) and sets NoRefs at +0xD.
// Callees: CCharString::MakeOwnCopyOfData 0x0099EAF0, CBasicString<char>::Append(char, long count) 0x009A0460
// (label "String_FillRange"), operator new 0x00BFEA1A, CBasicString<char>::CBasicString(const char*) 0x009A0590.
// Model as in the landed 0x0099F040 operator=(char): 4-byte handle on a packed 17-byte block
// {PData +0, StringLength +4, DataLength:31 +8, UseFastExtend:1 +0xC, NoRefs +0xD}.
// Shape: with data, unshare and append the character once; without, `return *this = c;` through an inline copy of
// operator=(char) (its unassign folds away on the null arm); inlining puts the {c, 0} buffer in the dead argument
// slot, which a buffer written directly in this body does not get.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined this strongly out of line over a local model, so the
//   includers that emit the shared engine body (fable_string.h FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29 operator+=(char); Codex pass 32
//   row 0x0099F7A0) gave LNK2005 in the /FORCE link. The row now includes that body and takes its address in an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Inferred: FableWin.pdb keeps this function in lib_char_string.obj and the retail address lies in the char-string block
//   (0x0099E9B0..0x009A0590), so retail may have defined it non-inline in that TU with its callers 0x0099F600 / 0x0099F7A0 as
//   TU-mates; one row per TU cannot express that, and the shared header carries it as an inline (Codex pass 32). Object mode revisits it.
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
// Fidelity: scaffolding, not retail: takes the address of the shared CCharString::operator+=(char) so this object emits it out of
// line as a pick-any COMDAT (retail 0x0099F180 is that out-of-line copy). Internal to this TU; never called.
const CCharString& (CCharString::* ReferenceAppendChar())(char)
{
    return &CCharString::operator+=;
}
}
