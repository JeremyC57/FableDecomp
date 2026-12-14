// CWideString::MakeOwnCopyOfData() -- copy-on-write for wide strings: when the shared block has more than one owner, clone its text into a fresh block, drop our reference to the old one and adopt the clone
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099B560, length 128 bytes.
// Label correction: the manifest's "CCharString::MakeOwnCopyOfData" is the narrow twin (landed 0x0099EAF0, same
// shape); this body copies 16-bit text into the 16-byte CWideStringData block and calls CWideString::UnassignString.
// Callees: operator new @ 0x00BFEA1A (0x10 bytes), basic_string<wchar_t>::_M_range_initialize(first, last,
// const forward_iterator_tag&) @ 0x0099C670, CWideString::UnassignString @ 0x0099B4D0 (landed).
// Layout: CWideStringData = STLport basic_string<wchar_t> {_M_start, _M_finish, _M_end_of_storage}, NoRefs +0xc.
// Shape: the landed narrow MakeOwnCopyOfData with the wide block constructor inlined (as CWideString::AllocStringData
// 0x0099B3C0: _String_base over the allocator proxy, the open-coded wcslen, the out-of-line range initialise); with no
// argument slot to reuse, the iterator tag temporary takes the high byte of the `push ecx` frame word
// (`lea ecx,[esp+0Fh]`); the text pointer is read before the allocation (edi) and the clone is published after
// UnassignString even when the allocation failed.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099b560 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MakeOwnCopyOfData@CWideString@@IAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

// Fidelity: scaffolding, not retail. Instantiate the shared member
// without adding a second external owner.
namespace {
template<class T> struct WideMember : T {
    static void Reference() { (void)&WideMember::MakeOwnCopyOfData; }
};
template struct WideMember<CWideString>;
}
