// C2DBoxI::C2DBoxI(const C2DCoordI& centre, long radius) -- box of half-width `radius` around a point
// Leaf: ??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00434740, length 44 bytes. No callees.
// Layout from the PDB (C2DBoxI: TLX +0, TLY +4, BRX +8, BRY +0xc; C2DCoordI: X +0, Y +4).
// Member-initialiser order: TLX = c.X - r, TLY = c.Y - r, BRX = c.X + r, BRY = c.Y + r; `this`
// is moved to eax up front and returned (constructor), radius lives in edx, the centre in ecx.
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00434740): the body is the shared inline C2DBoxI(const C2DCoordI&, long) of
//   engine/C2DBoxI.h (opt-in FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS: the four direct initialisers, the text this row had; the Codex pass
//   31 row 0x00642AA0 emits it pick-any from there, EQ to this address), so this object emits it as a pick-any COMDAT, not a strong copy.
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#include <new>
#include "engine/C2DBoxI.h"

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf86 / nf88; the 0x004371A0 / 0x0041C780 form): a placement construction through the
//   header's inline constructor with inline expansion switched off for this one helper, so this object emits the constructor out of line
//   as a pick-any COMDAT. Internal to this TU (hashed name); never called.
#pragma inline_depth(0)
void ReferenceCentreRadiusBoxCtor(void* where, const C2DCoordI& centre, long radius)
{
    new (where) C2DBoxI(centre, radius);
}
#pragma inline_depth()
}
