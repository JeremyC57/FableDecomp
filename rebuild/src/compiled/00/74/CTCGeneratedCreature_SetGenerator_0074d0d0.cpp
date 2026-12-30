// CTCGeneratedCreature::SetGenerator(const CThing&) -- sets PGenerator (+0xc) to the generator through a temporary CIntelligentPointer<const CThing>
// Leaf: ?SetGenerator@CTCGeneratedCreature@@QAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074D0D0, oracle length 71 bytes.
// Form: an inline member, tc_creature_generator.hpp line 27 (line records of FableWin.pdb).
// The temporary (class table 0x01237F1C) is made with the inlined constructor (base constructor 0x00A01B10, SetPItem 0x00A01B90), its item is
// read back with GetPItem 0x00A01B50 into the member, and it is destroyed with 0x00A01C10.
// Name and signature: Ego_r.pdb and FableWin.pdb. The class and its member come from the shared header.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCGeneratedCreature.h"

inline void CTCGeneratedCreature::SetGenerator(const CThing& generator)
{
    PGenerator = &generator;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CTCGeneratedCreature::* ReferenceSetGenerator())(const CThing&)
{
    return &CTCGeneratedCreature::SetGenerator;
}
}
