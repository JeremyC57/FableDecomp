// CScriptThing::operator==(const CScriptThing& other) const -- compare the two counted pointers' implementations through the protected virtual IsEqualTo (slot 78)
// Leaf: ??8CScriptThing@@QBE_NABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AAE20, length 22 bytes (32 with padding). 8 callers (0x00CBEF0D,
// 0x00E6B4F6, 0x00E8623E ...); the landed callers bind ??8CScriptThing@@QBE_NABV0@@Z (Ego_r.pdb / FableWin.pdb spelling).
// engine/CScriptThing.h retail branch (FABLE_RETAIL_NSCRIPT): PImp +0x04 (CCountedPointer<CScriptThing>::Data), the pointee's
// vtable slot 78 (+0x138) ?IsEqualTo@CScriptThing@@MBE_NABV1@@Z (FableWin.pdb; rtti-vtables.tsv CScriptThing 0x01238C8C slot 78)
// takes the other implementation and returns the bool straight through the tail jump.
// Shape: `mov ecx,[ecx+4] ; mov eax,[esp+4] ; mov eax,[eax+4] ; mov edx,[ecx] ; mov [esp+4],eax ; jmp [edx+138h]`.
// Coordinator fix (pass 33 rows kit g13, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??8CScriptThing@@QBE_NABV0@@Z once per
//   user that did not inline every call, as a pick-any COMDAT. This row defined it strongly, so Codex pass 33 row 0x00E01900 (which
//   inlines one use and emits the copy) gave LNK2005 in the real link. The body now lives in the shared engine/CScriptThingOperatorEq.h
//   (the same text as this row's and 0x00E01900's), and this row emits the one pick-any COMDAT through an anonymous-namespace helper that
//   takes its own address (GOTCHAS nf86 / nf88; EXTRA_RULES 2026-12-08 B12A 1: a self-address helper is allowed).
//   Was: the same body as a strong out-of-line definition (4 lines).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptThingOperatorEq.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x008AAE20 is that out-of-line copy). Internal to this TU; never called.
typedef bool (CScriptThing::*OwnerFn)(const CScriptThing&) const;
OwnerFn ReferenceOwner() { return &CScriptThing::operator==; }
}
