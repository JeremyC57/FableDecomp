// CTCCreatureOpinionOfHero::ResetLastOpinionReactionFrame() -- restart the opinion-reaction timer at the current world frame
// Leaf: ?ResetLastOpinionReactionFrame@CTCCreatureOpinionOfHero@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CEAE0, 18 bytes, plain `ret`.
// Re-identified (agentNF14 2026-11-11; the catalog called it CTCHeroExperience::AddSuccessfulBlockParry, landed as a free __fastcall
// stub over a local pad struct): FableWin.pdb ?ResetLastOpinionReactionFrame@CTCCreatureOpinionOfHero@@QAEXXZ, already declared at this
// address by engine/CTCCreatureOpinionOfHero.h (FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_GREET, chunk 795); its one caller 0x0092FFF8
// (in CAIStateGroup greet code) calls it on the TCI_CREATURE_OPINION_OF_HERO (79) component right after setting its interacted /
// greeted flags +0x340 / +0x341, and the body stores the frame to LastOpinionReactionFrame +0x0C (Ego_r.pdb layout, the only setter
// of that member in the FableWin name set).
// Callees: CTCBase::GetWorld() const @ 0x00686A70 (result unused), CWorld::GetFrame() @ 0x0049D870 (static __fastcall).
// HP35 (2026-12-01, F564-1 unit with 0x00960760): the member's body moves into the header (opt-in
//   FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_RESETREACTIONFRAME_INLINE; FableWin's twin of 0x00960760, 0x02C2B2A0, expands it), so 0x00960760's
//   object emits the inline copy pick-any; this row's strong out-of-line definition would clash with it (LNK2005, definer link). The row now
//   takes the header's inline body in the nf88 owner form; leaf bytes unchanged, COMDAT selection nodup -> pick-any.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_GREET
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_RESETREACTIONFRAME_INLINE
#include "engine/ETCInterfaceType.h"
enum EOpinionAttitudeType { };                              // Ego_r.pdb enum (enumerators not used here; engine/COpinionDeedReactionDef.h spelling)
#include "engine/CWorld.h"                                  // before the class: the inline body needs CWorld complete
#include "engine/CTCCreatureOpinionOfHero.h"

// The body is the one inline definition in engine/CTCCreatureOpinionOfHero.h (FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_RESETREACTIONFRAME_INLINE).
// Fidelity: scaffolding, not retail (nf86 / nf88 owner form, GOTCHAS nf140 / nf387): the address reference below makes VC7.1 emit the
//   inline body as a pick-any COMDAT, as every includer does (retail's 0x006CEAE0 is that COMDAT; 0x00960760 expands it).
namespace {
// Internal to this TU; never called.
void (CTCCreatureOpinionOfHero::*ReferenceResetLastOpinionReactionFrame())()
{
    return &CTCCreatureOpinionOfHero::ResetLastOpinionReactionFrame;
}
}
