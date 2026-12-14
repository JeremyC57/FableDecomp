// CWideString::operator=(const CWideString&) @ 0x0099B7D0.
// Leaf: ??4CWideString@@QAEABV0@ABV0@@Z
//
// Genuine C++ reconstruction (real statements only, no inline assembly).
//
// CWideString is a refcounted-string wrapper (mirror of CCharString's
// operator=, but the shared representation's refcount lives at +0x0C
// instead of CCharString's layout). The object itself is a single pointer
// to a shared CWideStringData block; operator= implements classic
// copy-on-write refcount transfer:
//
//   if (&rhs == this) return *this;              // self-assign guard
//   if (rhs.data != this->data) {
//       if (this->data != 0) this->Release();    // drop old share
//       if (rhs.data != 0) {
//           this->data = rhs.data;                // take new share
//           ++this->data->refCount;                // refCount at data+0x0C
//       }
//   }
//   return *this;
//
// Release() is a private thiscall member (ecx=this) that itself inspects
// this->data and frees/decrements as needed -- the retail call site loads
// ecx from esi (this), not from the data pointer in eax, so Release is
// modeled as a method on CWideString, not on the data block.
//
// Retail codegen notes that pin this exact spelling:
//  * The `this` pointer is cached into esi and the rhs pointer into edi at
//    entry (`mov edi,[esp+0xC]` / `mov esi,ecx`) -- both are used repeatedly
//    across the three comparisons/branches, matching /O2 register caching
//    of `this` and `&rhs` rather than re-deriving them.
//  * The self-assign check compares the two POINTERS (edi vs esi), i.e.
//    `&rhs != this`, not a data-pointer comparison.
//  * The data-identity check compares `*edi` (rhs.data) against a value
//    loaded once into eax (`mov eax,[esi]` = this->data), i.e.
//    `rhs.data != this->data`.
//  * Release() is only called when the OLD data pointer (eax, captured
//    before the call) is non-null -- test eax,eax / je skip.
//  * After the (possible) Release call, the code RE-LOADS `eax = [edi]`
//    (rhs.data) fresh rather than reusing a stale register, matching a
//    second dereference of rhs.data post-call.
//  * The store `this->data = rhs.data` and the refcount increment
//    `++rhs.data->refCount` (at +0x0C) only happen when rhs.data != 0.
//  * Return value is `this` (mov eax,esi before epilogue), and the callee
//    pops the single stack argument (`ret 4`), consistent with thiscall
//    taking a const-ref stack argument.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??4CWideString@@QAEABV0@ABV0@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x0099C1E0, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (35 lines).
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

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x0099B7D0 is that out-of-line copy). Internal to this TU; never called.
typedef const CWideString& (CWideString::*OwnerFn)(const CWideString&);
OwnerFn ReferenceOwner() { return &CWideString::operator=; }
}
