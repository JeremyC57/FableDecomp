// CPlane::CPlane() -- empty: the normal and the distance are left as they are; returns this
// Leaf: ??0CPlane@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0063EC80, 3 bytes. The row landed through a class of its own; it stands on engine/CPlane.h now (kit C_CTORBODY_1).
// Name: FableWin.pdb. Ego_r.pdb and FableWin.pdb flag the constructor as written, not compiler-generated; its body is the empty one of the header.
#define FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22
#define FABLE_RETAIL_CPLANE_LINE      // the three-point Initialise that the header's other constructor calls
#include "engine/CPlane.h"

namespace {   // Fidelity: scaffolding, not retail
// Inline-budget: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
CPlane* ConstructOne()
{
    return new CPlane();
}
#pragma inline_depth()
}
