// CTCPerceiveThing::SetAsDirectlyAwareOfPerceivedThing()
// Leaf: ?SetAsDirectlyAwareOfPerceivedThing@CTCPerceiveThing@@QAEXXZ
// Name fix (PB1, kit PB1_HDRHOME_1): self respelt from the row-local stand-in
//   ?SetAsDirectlyAwareOfPerceivedThing@CTCPerceiveThing_Methods@@QAEXXZ to the Ego_r.pdb / FableWin.pdb spelling
//   ?SetAsDirectlyAwareOfPerceivedThing@CTCPerceiveThing@@QAEXXZ that five landed callers (0x00832840, 0x00849320, 0x0089D0E0, 0x0097A630,
//   0x0097CCD0) already bind; 0x00744D00 still binds a made-up ?..@CTCPerceiveAlert@@ spelling (unchanged, unresolved at HEAD). The body is
//   engine/CTCPerceiveThing.h's inline SetAsDirectlyAwareOfPerceivedThing (FABLE_RETAIL_CTCPERCEIVETHING_SMELL), emitted as the pick-any
//   COMDAT through the address-of helper (rule-3 inline + address-of home); the copy in the landed 0x00744B50 object is comdat_cmp
//   IDENTICAL. Divergence: Ego_r C13 line records put the body in tc_perceive_thing.cpp (lines 160-167); this tree's shared header defines
//   it inline, so the home is pick-any (identical copies).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007449B0, oracle length 36 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0Ch] ; call CBaseIntelligentPointer::GetPItem ; test eax,eax ; je R ; mov byte ptr [esi+30h],1 ; mov dword ptr [esi+1Ch],0 ; mov ecx,esi ; pop esi ; jmp <on directly aware> ; R: pop esi ; ret
// engine/CTCPerceiveThing.h (PDB): +0x0C CIntelligentPointer<CThing const> PerceivedThing, +0x1C
// FramesSinceDirectlyPerceivedThing, +0x30 DirectAwareness. If the perceived thing still exists,
// flag direct awareness, reset the staleness counter and tail-call the reaction at 0x00744730.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#include "engine/CTCPerceiveThing.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline CTCPerceiveThing::SetAsDirectlyAwareOfPerceivedThing so this object emits it out of
// line as a pick-any COMDAT (retail 0x007449B0 is that out-of-line copy). Internal to this TU; never called.
void (CTCPerceiveThing::* ReferenceSetAsDirectlyAwareOfPerceivedThing())()
{
    return &CTCPerceiveThing::SetAsDirectlyAwareOfPerceivedThing;
}
}