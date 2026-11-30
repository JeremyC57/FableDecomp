// CAIBrain::EnableCreatureAutoPlacing() -- clear InitialisedCreaturePosition (+0x8F) so the brain places its creature again
// Leaf: ?EnableCreatureAutoPlacing@CAIBrain@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088B6E0: mov byte ptr [ecx+8Fh],0 ; ret.
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the stand-in C0088b6e0::M replaced by the shared
//   engine/CAIBrain.h: the declaration under FABLE_RETAIL_AI_RELATIONSHIPS_PASS29 (the opt-in of the landed caller 0x00832260) and the
//   header's InitialisedCreaturePosition +0x8F. Defined on the real class in the PDB spelling ?EnableCreatureAutoPlacing@CAIBrain@@QAEXXZ,
//   which the table already binds to this address (witness 0x00832260). Was ?M@C0088b6e0@@QAEXXZ.
#define FABLE_RETAIL_AI_RELATIONSHIPS_PASS29
#include "engine/CAIBrain.h"
void CAIBrain::EnableCreatureAutoPlacing()
{
    InitialisedCreaturePosition = false;
}
