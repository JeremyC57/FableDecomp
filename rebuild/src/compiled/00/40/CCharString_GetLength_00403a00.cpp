// CCharString::GetLength() const -- number of characters in the string, 0 when it has no representation
// Retail: Fable.exe (TLC, VC7.1) @ 0x00403A00, 11 bytes. Callees: none.
//
// CCharString is the engine's reference-counted narrow string. An object holds a single pointer to a
// shared representation block; a null pointer is the canonical empty string, so the length is read from
// the block when there is one and is otherwise zero.
//
// Matching: the null test is written as an early return so the zero path is the fall-through.
// Representation block: character storage and the cached length.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00403a00 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetLength@CCharString@@QBEJXZ
// Flags: /O2 /Oy /W3
// FableWin stream 548, S_FRAMEPROC 0x28020. The inline member is in the shared header.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"

// Fidelity: scaffolding, not retail. Materialize this inline member alone.
namespace {
    typedef long (CCharString::*Accessor)() const;
    Accessor GetAccessor() { return &CCharString::GetLength; }
}
