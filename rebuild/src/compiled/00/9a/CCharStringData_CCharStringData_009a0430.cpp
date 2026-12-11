// CCharStringData::~CCharStringData() -- destroys the shared string block's CBasicString<char>: frees the buffer (array delete), zeroes the lengths, keeps the UseFastExtend bit
// Leaf: ??1CCharStringData@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A0430, 44 bytes (+ int3 padding). Callee: operator delete[] @ 0x00BFEB1C (MSVCR71 ??_V).
// Identity: the manifest label LHHttpDocumentParts::~LHHttpDocumentParts is propagated (wrong class: no +8 word there). The
// row has no callers and is a byte twin of 0x009A0190 (modelled as CBasicString<char>::~CBasicString) inside the same
// CBasicString<char> TU block. Ego_r.pdb CCharStringData (17 bytes) = CBasicString<char> Data +0 and long NoRefs +0x0D; the
// CCharString release 0x0099E9B0 inlines exactly this destructor before `operator delete`. Taking the wrapper's destructor
// for this copy gives each retail address its own symbol; which twin is which is not proven.
// Shape: the member's inline destructor is the whole body (NoRefs has none).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined this strongly out of line over a local model, while the
//   landed char-string rows 0x0099E9B0 / 0x0099EA60 / 0x0099EAF0 / 0x0099EC30 / 0x0099F100 and Codex pass 32 rows 0x0099F600 /
//   0x0099F7A0 emit the shared body (fable_string.h FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23 `~CCharStringData() { }`, then the
//   CBasicString<char> member destructor) as a pick-any COMDAT: LNK2005 in the /FORCE link. The row now includes that body and calls
//   it, qualified, from an anonymous-namespace helper compiled at inline_depth(0), so it emits the one pick-any COMDAT like every
//   includer (GOTCHAS nf86 / nf88; the qualified-destructor form of 0x00C56E60, NF423).
//   Inferred: the retail address lies in the char-string block (0x0099E9B0..0x009A0590) and FableWin.pdb keeps ~CCharStringData in
//   lib_char_string.obj, so retail may have defined it non-inline in that TU; the shared header carries it as an inline (Codex pass 32).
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
// Fidelity: scaffolding, not retail: a qualified call of the shared CCharStringData destructor, not inlined, so this object emits it
// out of line as a pick-any COMDAT (retail 0x009A0430 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitCCharStringDataDestructor(CCharStringData* data)
{
    data->CCharStringData::~CCharStringData();
}
#pragma inline_depth()
}
