// CScriptThing::CScriptThing() -- default constructor: the CBaseClass base, the CScriptThing vtable, and a null PImp counted pointer
// Leaf: ??0CScriptThing@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E7B40, 26 bytes, thiscall, plain `ret`, returns this.
// Identity: stores vtable 0x01238C8C (RTTI .?AVCScriptThing@@, direct base CBaseClass whose ctor 0x0099A2D0 it calls); Ego_r.pdb ??0CScriptThing@@QAE@XZ and member PImp (CCountedPointer<CScriptThing>, +4); 70 callers (by-value CScriptThing temporaries; agent950 F014 used it as the CScriptThing() member ctor).
// Shape (family K014, representative 0x006E7B40): out-of-line base ctor, then the vtable store, then the embedded
//   CCountedPointer's inline default ctor zeroing Data/Info through one zero register (a member object with its own
//   inline ctor stores after the vtable). Header debt: engine/CScriptThing.h (where present) flattens the vptr into data, so the
//   class is modelled locally from the PDB layout.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows 0x00CFBDF0,
//   0x00D27D20, 0x00E2EC30) gave LNK2005 in the /FORCE link. The row now includes the shared header body (the
//   FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31 block: `inline CScriptThing::CScriptThing() {}`) and constructs one through placement
//   new in an anonymous-namespace helper compiled at inline_depth(0), so it emits the one pick-any COMDAT like every includer
//   (GOTCHAS nf86 / nf88; the placement-new form of 0x00873A10 / NF542).
//   Was: an out-of-line definition of the same text over engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT).
#include "fable_compiler.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31            // ~CScriptThing is inline in Fable.exe: the ??_G copy is then 0x004AB170
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#include "engine/CScriptThing.h"
#include <new>
namespace {
// Fidelity: scaffolding, not retail: constructs a CScriptThing in place, not inlined, so this object emits the shared default
// constructor out of line as a pick-any COMDAT (retail 0x006E7B40 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitCScriptThingConstructor(void* where)
{
    new (where) CScriptThing();
}
// Fidelity: scaffolding, not retail: names ~CScriptThing outside the vtable first; VC7.1 then expands the member's destruction into the
// ??_G copy, as the home row 0x004AB170 does with the same helper. Internal to this TU; never called.
void ReferenceScriptThingDestructor(CScriptThing& thing)
{
    thing.CScriptThing::~CScriptThing();
}
#pragma inline_depth()
}
