// NHitLocations::CHitLocation::~CHitLocation() -- release the two def pointers (PArmourDef +0x08, then PDef +0x04)
// Leaf: ??1CHitLocation@NHitLocations@@QAE@XZ
// Retail: Fable.exe @ 0x004DA6C8, 47 bytes; size-optimised module (`and dword ptr [esi+8],0`). No out-of-line callee.
// Name: Ego_r.pdb / FableWin.pdb; the class has no vtable (sizeof 24). Was the made-up ~CHitLocation_004da6c8.
//   Both type records flag it compiler-generated: it is inline (pick-any) here, with an empty body.
#pragma optimize("s", on)
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThing.h"
#include "engine/NHitLocations_CHitLocation.h"

inline NHitLocations::CHitLocation::~CHitLocation()
{
}

namespace {
// Fidelity: scaffolding, not retail: destroys an object, so that VC7.1 emits the inline function. Never called.
void EmitCHitLocationDestructor(NHitLocations::CHitLocation* p)
{
    p->NHitLocations::CHitLocation::~CHitLocation();
}
}
