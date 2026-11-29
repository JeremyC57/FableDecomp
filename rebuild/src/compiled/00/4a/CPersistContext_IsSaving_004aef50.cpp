// CPersistContext::IsSaving() -- true (as a full-register long) when the context writes: Mode 1 (text save) or Mode 3 (binary save)
// Leaf: ?IsSaving@CPersistContext@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AEF50, length 22 bytes.
// Callees: none. The catalog label "IsBinary" is propagated/misread: the constructors (0x009BAE10 Mode 1 + PStringToSaveTo,
// 0x009BAE30 Mode 2 + PLoadStream, 0x009BAE50 Mode 3 + PSaveStream, 0x009BADD0 Mode 0 + PParser) make modes 1 and 3 the two
// SAVING modes (text and binary), so the test is "is saving", not "is binary".
// Shape: `mov eax,[ecx+18h] ; cmp eax,1 ; je ; cmp eax,3 ; je ; xor eax,eax ; ret ; mov eax,1 ; ret` -- the `||` of two
// compares returned as a long (a bool result would be `mov al,1` / `xor al,al`).
// Layout: CPersistContext from engine/CPersistContext.h (Ego_r.pdb, 0x2c bytes; Mode +0x18).
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x004AEF50): IsSaving is the shared in-class inline body of engine/CPersistContext.h
//   (`Mode==MODE_SAVE_TEXT||Mode==MODE_SAVE_BINARY`, the body every includer, e.g. Codex pass 31 row 0x00B079B0, emits pick-any), so this
//   object emits it as a pick-any COMDAT, not a strong copy (the local CPersistContext model is gone).
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf88): takes the address of the header's inline member so this object emits it as a pick-any
//   COMDAT. Internal to this TU (hashed name), never called.
bool (CPersistContext::* ReferenceSavingTest())() const
{
    return &CPersistContext::IsSaving;
}
}
