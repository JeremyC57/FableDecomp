// CWideString::AllocStringData(const wchar_t* text, long length) -- allocate a shared 16-byte wide-string block (an STLport basic_string<wchar_t> plus the owner count) for `text`: the whole NUL-terminated text when length is -1, else `length` characters; the new block has one owner
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099B3C0, length 121 bytes (ret 8).
// Label correction: the manifest's "CCharString::AllocStringData" is the narrow twin (0x0099EA60); this body works on
// 16-bit characters and the 16-byte CWideStringData block, so it is CWideString's (the landed CWideString literal
// constructor 0x0099B6B0 calls AllocStringData(text, -1)).
// Callees: operator new @ 0x00BFEA1A (0x10 bytes), basic_string<wchar_t>::_M_range_initialize(first, last,
// const forward_iterator_tag&) @ 0x0099C670 (`ret 0Ch`: allocates last-first+1 characters, copies, terminates).
// Layout: CWideStringData = STLport basic_string<wchar_t> {_M_start +0, _M_finish +4, _M_end_of_storage +8}, NoRefs
// +0xc (Ego_r.pdb's 32-byte block is the debug basic_string).
// Shape: one operator new hoisted above the length test (each arm keeps its own null test returning 0); both arms
// inline the STLport constructors -- _String_base(const allocator&) with _M_start(0), _M_finish(0) and the
// end-of-storage pointer in an _STLP_alloc_proxy over the default allocator temporary (the plain three-pointer model
// schedules the tag's `lea` above the zero stores), then `_M_range_initialize(s, s + n)`, whose const-ref iterator
// tag temporary is homed in the dead `text` argument slot (`lea edx,[esp+0Ch]`); traits::length is the open-coded
// word scan. The two arms tail-merge into one call and the `NoRefs = 1` store; the `?:` form gives retail's block
// order (the if/return form places the (text, length) arm last and jumps back).
// Name fix (agentNF5 2026-11-10): AllocStringData is protected in both PDBs (IAE; engine fable_string.h declares it protected), was
//   public (QAE). The text type stays `unsigned short` (G), the retail spelling: owner decision 2026-10-29 (FINDINGS_LOG, GOTCHAS:
//   retail shares one STLport uninitialized_fill_n 0x005123A0 between vector<unsigned short> and the wide string, so no /Zc:wchar_t).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099b3c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AllocStringData@CWideString@@IAEPAVCWideStringData@@PBGJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

// Fidelity: scaffolding, not retail. Instantiate the shared member
// without adding a second external owner.
namespace {
template<class T> struct WideMember : T {
    static void Reference() { (void)&WideMember::AllocStringData; }
};
template struct WideMember<CWideString>;
}
