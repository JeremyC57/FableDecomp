//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CTCPerceiveThing::IsAwareOfThing()
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00643B3B, oracle length 25 bytes.
//   Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//   (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//   
//   Retail bytes:  fld [__real@0] ; fld [ecx+18h] ; fucompp ; fnstsw ax ; test ah,44h ; jnp T ; xor eax,eax ; ret ; T: xor eax,eax ; inc eax ; ret
//   engine/CTCPerceiveThing.h (PDB): +0x18 float AwarenessTimer. Aware while the timer is non-zero.
//   The 0.0f literal is loaded from .rdata (0x0122DEDC) and the result is materialised as a 32-bit
//   0/1 (xor/inc), i.e. an int-sized boolean rather than a `bool` in al.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00643b3b (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ
// Flags: /O2 /Oy /W3 /Os
// FableWin 01F43D20. The live awareness timer has a floating zero sentinel.
// Coordinator fix (pass 33 rows kit g14, route R-LNK2005-HEADER, 2026-12-14): a user that sees this body inline emits its out-of-line
//   copy as a pick-any COMDAT; this row defined it strongly, so Codex pass 33 row 0x00745840 (which needs the body: declared only it
//   DIFFERs) gave LNK2005 in the real link. The body now lives in the shared engine/CTCPerceiveThingIsAwareOfThing.h (0x00745840's text, the same
//   statements as this row's), and this row emits the one pick-any COMDAT through an anonymous-namespace helper that names its own
//   leaf (GOTCHAS nf86 / nf88; EXTRA_RULES 2026-11-20 / 2026-12-08 B12A 1: a self-address helper is allowed).
//   Was: the same body as a strong out-of-line definition (4 lines).
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#include "engine/CTCPerceiveThing.h"

#include "engine/CTCPerceiveThingIsAwareOfThing.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x00643B3B is that out-of-line copy). Internal to this TU; never called.
typedef bool (CTCPerceiveThing::*OwnerFn)() const;
OwnerFn ReferenceOwner() { return &CTCPerceiveThing::IsAwareOfThing; }
}
