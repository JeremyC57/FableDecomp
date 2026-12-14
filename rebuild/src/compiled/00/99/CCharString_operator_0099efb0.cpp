// CCharString::operator=(const CCharString& other) -- share the other string's data block (its reference count bumped), releasing ours first; self-assignment is a no-op
// Leaf: ??4CCharString@@QAEABV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099EFB0, 42 bytes (`ret 4`).
// Name (agentNF22, Codex pass 21 queue): Ego_r.pdb + FableWin.pdb ??4CCharString@@QAEABV0@ABV0@@Z (fable_string.h declares it so). Was the
//   __fastcall stand-in CCharString_operator_assign(CCharString*, void*, CCharString*) over a local CCharString model.
// Callees: CCharString::UnassignString() 0x0099E9B0 (protected, out of line). Layout: the retail fable_string.h branch
//   (FABLE_RETAIL_CCHARSTRING): CCharStringData { CBasicString<char> Data; long NoRefs; } packed, NoRefs +0x0D; NoRefs is protected
//   there, so the header opt-in FABLE_RETAIL_CCHARSTRINGDATA_FRIEND makes CCharString a friend.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??4CCharString@@QAEABV0@ABV0@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x0099FB60, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (16 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??4CCharString@@QAEABV0@ABV0@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x0099FB60, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (21 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??4CCharString@@QAEABV0@ABV0@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x0099FB60, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (21 lines).
#define FABLE_RETAIL_CCHARSTRING_LIST_ASSIGN_PASS32
#define FABLE_RETAIL_CCHARSTRING_PLUS_EQUALS_INLINE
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
#include "stlport/fable_containers.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x0099EFB0 is that out-of-line copy). Internal to this TU; never called.
typedef const CCharString& (CCharString::*OwnerFn)(const CCharString&);
OwnerFn ReferenceOwner() { return &CCharString::operator=; }
}
