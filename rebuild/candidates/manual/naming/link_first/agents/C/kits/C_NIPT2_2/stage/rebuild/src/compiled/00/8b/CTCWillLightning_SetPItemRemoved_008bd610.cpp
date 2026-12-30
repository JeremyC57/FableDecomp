// CTCWillLightning::SetPItemRemoved(CIntelligentPointer<CThing> item) -- remember the item the lightning spell took from the caster's hands (the by-value pointer is assigned, then destroyed)
// Leaf: ?SetPItemRemoved@CTCWillLightning@@QAEXV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BD610, `ret 8` (the 8-byte pointer by value).
// Identity: Ego_d.pdb and FableWin.pdb (not in Ego_r.pdb) ?SetPItemRemoved@CTCWillLightning@@QAEXV?$CIntelligentPointer@VCThing@@@@@Z; PItemRemoved +0x11.
// Form: an inline member, tc_will_lightning.hpp line 32 (line records of FableWin.pdb). Retail expands it in CCreatureAction_CastWillLightningSpell::Initialise 0x008B9C90.
// Callees: CIntelligentPointer<CThing>::operator= (FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN), ~CIntelligentPointer of the argument.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_CAST_SETTERS
#include "engine/CThing.h"
#include "engine/CTCWillLightning.h"

// The body is the inline member in engine/CTCWillLightning.h (FABLE_RETAIL_CTCWILLLIGHTNING_CAST_SETTERS).
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CTCWillLightning::* ReferenceSetPItemRemoved())(CIntelligentPointer<CThing>)
{
    return &CTCWillLightning::SetPItemRemoved;
}
}
