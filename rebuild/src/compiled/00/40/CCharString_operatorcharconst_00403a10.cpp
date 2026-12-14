// CCharString::operator const char*() const -- the string's characters, or the shared empty string when it has no representation
// Retail: Fable.exe (TLC, VC7.1) @ 0x00403A10, 15 bytes. Callees: none (reads g_EmptyCharString_0129AAF4).
//
// The conversion every C-API call on a CCharString goes through. The object holds one pointer to its
// shared representation block; when that is null the string is empty and the address of the global
// empty-string sentinel is returned so callers always get a valid, terminated buffer. Otherwise the
// block's character storage is returned directly (it is the block's first member).
//
// Matching: `if (r == 0) return sentinel;` keeps the null path as the fall-through (`test; jne` then
// `mov eax,imm32; ret`), and the sentinel is returned as the address of a global, not a load. The oracle
// slice is longer than the function; only the leading 15 bytes up to the first `ret` are this routine.

// Representation block: character storage first, so `rep->data` is a single load.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Shared empty-string sentinel.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00403a10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetAsCharArray@CCharString@@QBEPBDXZ
// Flags: /O2 /Oy /W3
// FableWin stream 548, S_FRAMEPROC 0x28020. The inline member is in the shared header.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"

// Fidelity: scaffolding, not retail. Materialize this inline member alone.
namespace {
    typedef const char* (CCharString::*Accessor)() const;
    Accessor GetAccessor() { return &CCharString::GetAsCharArray; }
}
