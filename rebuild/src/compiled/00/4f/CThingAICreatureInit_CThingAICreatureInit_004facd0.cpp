// CThingAICreatureInit::CThingAICreatureInit(CThingPhysical* original, CThingPhysical* previous, bool playerCharacter, const CCharString& scriptName, const CCharString& overridingBrainName, bool drawable) -- build the creature-init record: the two things, copies of the two names, the flags, placed at the end of the list, no auto-placing, no home or work building
// Leaf: ??0CThingAICreatureInit@@QAE@PAVCThingPhysical@@0_NABVCCharString@@21@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FACD0, 77 bytes. Callees: CCharString::CCharString(const CCharString&)
// @ 0x0099EC30 (out of line, so CCharString is modelled locally rather than through fable_string.h).
// Shape: layout as the PDB (0x1c bytes): OriginalThing +0, PreviousThing +4, ScriptName +8, OverridingBrainName +0xc,
// PlayerCharacter +0x10, Drawable +0x11, PlaceAtEndOfList +0x12, EnableCreatureAutoPlacing +0x13, HomeBuilding +0x14,
// WorkBuilding +0x18. `ret 18h` = six arguments.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 row 0x0062CBB0) gave
//   LNK2005 in the /FORCE link. The row now includes the shared engine/CThingAICreatureInit.h body (FABLE_RETAIL_CTHINGAICREATUREINIT_
//   CTOR_BODY, the row's member initialiser list) and constructs one through placement new in an anonymous-namespace helper compiled
//   at inline_depth(0), so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x00873A10 / NF542).
//   Was: a local CThingAICreatureInit / CCharString model with an out-of-line constructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#include "fable_string.h"
#include "engine/CThingAICreatureInit.h"
#include <new>
namespace {
// Fidelity: scaffolding, not retail: constructs a CThingAICreatureInit in place, not inlined, so this object emits the shared
// constructor out of line as a pick-any COMDAT (retail 0x004FACD0 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitCThingAICreatureInitConstructor(void* where, CThingPhysical* original, CThingPhysical* previous, bool playerCharacter,
                                         const CCharString& scriptName, const CCharString& overridingBrainName, bool drawable)
{
    new (where) CThingAICreatureInit(original, previous, playerCharacter, scriptName, overridingBrainName, drawable);
}
#pragma inline_depth()
}
