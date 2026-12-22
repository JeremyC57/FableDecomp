// Mass::~Mass() -- nothing to release; the vftable is stored again
// Leaf: ??1Mass@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EE900.
// Name: it stores the class vftable 0x01288230 (RTTI .?AVMass@@) and returns; ??_GMass 0x008EE910 follows it; both PDBs.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_MASS_INLINE_DTOR_PASS26
#include "engine/Mass.h"

#pragma inline_depth(0)
namespace {
// Fidelity: scaffolding, not retail: calls the class's inline destructor, so that this file emits it as a pick-any copy, as every other unit does.
void DestroyMass(Mass* object)
{
    object->Mass::~Mass();
}
}
#pragma inline_depth()
