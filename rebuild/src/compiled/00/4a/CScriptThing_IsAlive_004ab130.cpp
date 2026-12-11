// CScriptThing::IsAlive() const -- script-handle proxy: false without an implementation object, else the implementation's IsAlive
// Leaf: ?IsAlive@CScriptThing@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AB130, 28 bytes, thiscall, `ret`: PImp.Data null -> 0; else `call [vtbl+12Ch]` (slot 75, the
//   same virtual on the implementation) and a 0/1 result.
// Identity (two sources): Ego_r.pdb 0x00429B90 / FableWin.pdb 0x018CD5F0 ?IsAlive@CScriptThing@@UBE_NXZ; CScriptThing vtable 0x01238C8C
//   slot 75 (engine/CScriptThing.h FABLE_RETAIL_NSCRIPT declares `virtual bool IsAlive() const; // 75 0x004AB130`); the 54 landed
//   callers already bind this spelling.
// Was: a non-virtual CScriptThing_Methods::IsAlive (int) on a derived stand-in over a local CScriptThingImplementation vtable model
//   (rebuild/src/compiled/00/4a/CScriptThing_IsAlive_004ab130.cpp).
// Header: engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT) over the shared engine/CCountedPointer.h, as 0x004AB170.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows 0x00E200B0,
//   0x00EEA240, 0x00E2EC30) gave LNK2005 in the /FORCE link. The row now includes the shared header body (the
//   FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30 block those rows use) and calls it, qualified, from an anonymous-namespace helper
//   compiled at inline_depth(0), so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; a virtual's address
//   would name a vcall thunk, so the call form of 0x00873A10 / NF542 is used).
//   Was: an out-of-line definition of the same text over engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#include "engine/CScriptThing.h"
namespace {
// Fidelity: scaffolding, not retail: a non-virtual call of the shared CScriptThing::IsAlive, not inlined, so this object emits it out
// of line as a pick-any COMDAT (retail 0x004AB130 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
bool EmitCScriptThingIsAlive(const CScriptThing& thing)
{
    return thing.CScriptThing::IsAlive();
}
#pragma inline_depth()
}
