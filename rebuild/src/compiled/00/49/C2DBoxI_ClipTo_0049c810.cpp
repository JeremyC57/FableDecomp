// C2DBoxI::ClipTo(const C2DBoxI& other) -- clamp each corner coordinate into the other box's range
// Leaf: ?ClipTo@C2DBoxI@@QAEXABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049C810, length 92 bytes. No callees.
// Layout from the PDB (TLX +0, TLY +4, BRX +8, BRY +0xc). Each coordinate is an
// `if (v < lo) v = lo; else if (v > hi) v = hi;` pair -- the stores are conditional (a ternary
// clamp would store unconditionally); VC lays the last pair out with the `>= lo` side at the end.
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x0049C810): the body is the shared inline ClipTo of engine/C2DBoxI.h (opt-in
//   FABLE_RETAIL_C2DBOXI + FABLE_RETAIL_C2DBOXI_CLIPTO_BODY; Ego_d.pdb places its line table in a header, so every caller's TU compiles it
//   and the linker keeps one COMDAT; the Codex pass 31 row 0x00642AA0 emits it pick-any, EQ to this address), so this object emits it as a
//   pick-any COMDAT, not a strong copy (the local C2DBoxI model is gone).
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_CLIPTO_BODY
#include "engine/C2DBoxI.h"

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf88): takes the address of the header's inline member so this object emits it as a pick-any
//   COMDAT. Internal to this TU (hashed name), never called.
void (C2DBoxI::* ReferenceBoxClip())(const C2DBoxI&)
{
    return &C2DBoxI::ClipTo;
}
}
