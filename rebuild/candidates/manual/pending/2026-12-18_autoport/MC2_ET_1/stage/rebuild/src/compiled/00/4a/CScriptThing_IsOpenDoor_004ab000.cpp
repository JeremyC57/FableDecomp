// CScriptThing::IsOpenDoor -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?IsOpenDoor@CScriptThing@@UBE_NXZ
// Inline-budget: depth(0) for the one scaffolding helper below, so the header's inline slot 64 is emitted out of line as its COMDAT (the graded body).
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n8, R520-2 port_onto_header): defined on the real class of engine/CScriptThing.h
//   (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 64, `// 64 0x004AB000`, the Ego_r.pdb / FableWin.pdb spelling), in the HP5 form of the
//   landed 0x004AB020 / 0x004AAFC0. Was ?IsOpenDoor@CScriptThing@@QAEDXZ (a local P / CScriptThing model: the pointee at +4, null -> 0,
//   else its own slot-64 virtual).
// Home change (kit MC2_ET_1, EXTRA_RULES 2026-12-18 rule 3 pilot home 1 of 20): the body moved to engine/CScriptThing.h as the in-class
//   slot 64 under FABLE_RETAIL_CSCRIPTTHING_INLINE_ISOPENDOOR (same text as the body this row defined), so this row's copy is the pick-any
//   COMDAT (selection 2) that the NScript rows which emit CScriptThing's vtable with the opt-in also carry (0x00E20600 and its unit,
//   0x00D129C0): one definition, no LNK2005 against a strong home. Same 18 bytes (MATCH).
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISOPENDOOR
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

// Fidelity: scaffolding, not retail: one out-of-line call of the header's inline slot 64 (inlining off for this helper only), so this
// TU emits ?IsOpenDoor@CScriptThing@@UBE_NXZ as its pick-any COMDAT; never called. Internal to this TU.
#pragma inline_depth(0)
namespace {
bool ReferenceIsOpenDoor(const CScriptThing& thing) { return thing.CScriptThing::IsOpenDoor(); }
}
