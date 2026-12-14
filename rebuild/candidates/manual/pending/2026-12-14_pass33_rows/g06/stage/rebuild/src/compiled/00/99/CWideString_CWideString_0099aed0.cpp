// CWideString::CWideString() -- the empty wide string: no data, one more live instance counted
// Leaf: ??0CWideString@@QAE@XZ
// Retail: Fable.exe @ 0x0099AED0, 15 bytes, thiscall plain `ret`, this in eax.
// Identity (proven): reloc_bindings already binds ??0CWideString@@QAE@XZ to 0x0099AED0 (twice; Ego_r.pdb / FableWin.pdb
// have ??0CWideString@@QAE@XZ). The instance counter it increments, 0x013BCA20, is the one the landed CWideString copy
// constructor 0x0099B720 increments (bound ?NoStrings@@3JA); the CCharString default constructor
// 0x0099E4B0 has the same shape but counts in 0x013BD800.
// Label correction: catalog "CCharString" (module CCharString).
// Callees: none. Globals: 0x013BCA20 ?NoStrings@@3JA (existing binding; descriptive name).
// Layout: Ego_r.pdb CWideString = { CWideStringData* PStringData } (4 bytes).
// Shape: `mov eax,ecx` first (the constructor returns this), then the zero store and the counter increment.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??0CWideString@@QAE@XZ
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x0099C1E0, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (14 lines).
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#define FABLE_RETAIL_WIDE_DEFAULT_PASS33
#define FABLE_RETAIL_WIDE_DESTROY_PASS33
#define FABLE_RETAIL_WIDE_ASSIGN_PASS33
#define FABLE_RETAIL_WIDE_APPEND_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>
#include <new>                                         // placement new (the scaffolding use below)

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x0099AED0 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitOwnerConstructor(void* where) { new (where) CWideString(); }
#pragma inline_depth()
}
