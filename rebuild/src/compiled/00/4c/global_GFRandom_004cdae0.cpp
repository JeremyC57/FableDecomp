// GFRandom(unsigned long range, unsigned long* seed) -- advance the caller's LCG seed (x * 0x24A1 + 0x24DF, then rotate right 13) and return it modulo range (0 for an empty range)
// Leaf: ?GFRandom@@YIKKPAK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CDAE0, length 48 bytes (47 + int3 padding), __fastcall (ecx = range,
// edx = seed), plain `ret`.
// Identity: Ego_r.pdb `?GFRandom@@YIKKPAK@Z` (unsigned long __fastcall GFRandom(unsigned long, unsigned long*)); 20+
// callers (0x004CEDD6, 0x0057B83D, 0x006D5638, ...). The catalog "GFRandom" is right.
// Callee: GFROR13(unsigned long) @ 0x00497890 (__fastcall, landed name).
// Shape: the stepped seed is stored before the rotate and the rotated value stored again; the modulo is unsigned (`div`)
// on the returned value, guarded by `range != 0` written as the taken arm (the `== 0` early return lays the zero
// exit out first).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows 0x0062CBB0,
//   0x0093FCD0) gave LNK2005 in the /FORCE link. The row now includes the shared engine/GFRandom.h body and takes its address in an
//   anonymous-namespace helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Was: a row-local strong definition (`*seed = *seed * 0x24a1 + 0x24df`) over a local GFROR13 declaration.
#include "engine/GFRandom.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared GFRandom so this object emits it out of line as a pick-any
// COMDAT (retail 0x004CDAE0 is that out-of-line copy). Internal to this TU; never called.
unsigned long (FABLE_FASTCALL* ReferenceGFRandom())(unsigned long, unsigned long*)
{
    return &GFRandom;
}
}
