// CScriptThing::GetName() const -- the implementation object's name, or the static empty string when there is no pointee
// Leaf: ?GetName@CScriptThing@@UBEABVCCharString@@XZ
// Inline-budget: depth(0) for the one scaffolding helper below, so the header's inline slot 1 is emitted out of line as its COMDAT (the graded body).
// Signature port (NF320, 2026-11-23): defined on the real class of engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT with the PDB return
//   type (was ?GetName@CScriptThing_Methods@@QAEPAXXZ); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this
//   PDB member here. The body forwards through the private PImp (CCountedPointer<CScriptThing>, Data at +0x04) as the landed NScript
//   in-TU copies spell it; the forwarded call is the pointee's own virtual (slot 1).
// mov eax,[ecx+4]; test eax,eax; jnz V; mov eax,offset CScriptThing::NullString; ret
// V: mov edx,[eax]; mov ecx,eax; jmp/call [edx+4]  (virtual slot 1 on PImp_Data)
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x0143E8EC is CScriptThing::NullString (Ego_r.pdb + FableWin.pdb `dynamic initializer
//   for 'CScriptThing::NullString'', initializer 0x01224C50 landed by agentFAM09).
// Preamble: the landed precedent CThingSwitch_vectordeletingdestructor_00ea86c0.cpp (CCountedPointer before the NScript class model).
// Respell (pass 33 rows, NullString unit, 2026-12-14): CScriptThing::NullString is protected in both PDBs (Ego_r / FableWin PUB32
//   ?NullString@CScriptThing@@1VCCharString@@A, Ego_d LF_STMEMBER 0xBCD2); this row takes the header's protected spelling.
// Home change (kit MC2_GETNAME_1, EXTRA_RULES 2026-12-18 rule 3 pilot home 19 of 20): the body is the in-class slot 1 of engine/CScriptThing.h
//   under FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33 (already in HEAD; the same text as the body this row defined), so this row's copy is
//   the pick-any COMDAT (selection 2) that the rows which expand GetName with the opt-in also carry (0x008D0C50, 0x008D0E00, 0x00E2E520,
//   0x00E39140, 0x00F08590, 0x00D93C30): one definition, no LNK2005 against a strong home. Same 18 bytes (MATCH).
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

// Fidelity: scaffolding, not retail: one out-of-line call of the header's inline slot 1 (inlining off for this helper only), so this
// TU emits ?GetName@CScriptThing@@UBEABVCCharString@@XZ as its pick-any COMDAT; never called. Internal to this TU.
#pragma inline_depth(0)
namespace {
const CCharString& ReferenceGetName(const CScriptThing& thing) { return thing.CScriptThing::GetName(); }
}
