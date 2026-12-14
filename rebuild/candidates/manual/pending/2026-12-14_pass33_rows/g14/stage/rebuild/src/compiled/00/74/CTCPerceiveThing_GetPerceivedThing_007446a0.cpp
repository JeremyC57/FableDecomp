// CTCPerceiveThing::GetPerceivedThing() const -- the thing this perception component currently perceives
// Leaf: ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x007446A0, 8 bytes: `add ecx,0Ch ; jmp 0x00A01B50` (PerceivedThing.GetPItem(), tail call).
// Identity (two sources): Ego_r.pdb / FableWin.pdb ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ (the class's only accessor of
//   its CIntelligentPointer<const CThing> PerceivedThing, Ego_r struct_layouts +0x0C, the offset this body forwards); its 72 callers are
//   perception users (CTCCreatureOpinionOfHero::FrameUpdate / InformOfDeed, CThingFilter_IsPerceivingThing / IsAwareOfThing, CTCWife,
//   CTCCombat::IsToBlock ...) that use the result as a thing. The catalog's "_Cons_val<..CParticleMorphs..>" was a propagated label.
// Callees: ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ 0x00A01B50 (through CIntelligentPointer<const CThing>::Get()).
// Header: engine/CTCPerceiveThing.h (FABLE_RETAIL_CTCPERCEIVETHING), engine/CIntelligentPointer.h (FABLE_RETAIL_CINTELLIGENTPOINTER).
// Coordinator fix (pass 33 rows kit g14, route R-LNK2005-HEADER, 2026-12-14): a user that sees this body inline emits its out-of-line
//   copy as a pick-any COMDAT; this row defined it strongly, so Codex pass 33 row 0x00745840 (which needs the body: declared only it
//   DIFFERs) gave LNK2005 in the real link. The body now lives in the shared engine/CTCPerceiveThingGetPerceivedThing.h (0x00745840's text, the same
//   statements as this row's), and this row emits the one pick-any COMDAT through an anonymous-namespace helper that names its own
//   leaf (GOTCHAS nf86 / nf88; EXTRA_RULES 2026-11-20 / 2026-12-08 B12A 1: a self-address helper is allowed).
//   Was: the same body as a strong out-of-line definition (4 lines).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPERCEIVETHING
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCPerceiveThingGetPerceivedThing.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x007446A0 is that out-of-line copy). Internal to this TU; never called.
typedef const CThing* (CTCPerceiveThing::*OwnerFn)() const;
OwnerFn ReferenceOwner() { return &CTCPerceiveThing::GetPerceivedThing; }
}