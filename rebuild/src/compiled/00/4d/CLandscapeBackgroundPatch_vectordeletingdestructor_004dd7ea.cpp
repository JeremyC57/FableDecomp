// NHitLocations::CHitLocation::`scalar deleting destructor'(unsigned int) -- the destructor 0x004DA6C8, then operator delete when bit 0 is set; returns this
// Leaf: ??_GCHitLocation@NHitLocations@@QAEPAXI@Z
// Retail: Fable.exe @ 0x004DD7EA, 28 bytes, thiscall, `ret 4`; compiler-generated, non-virtual form.
// Callees: ??1CHitLocation@NHitLocations@@QAE@XZ 0x004DA6C8, operator delete 0x00BFE9BC.
// Was CLandscapeBackgroundPatch::VectorDeletingDtor (a label propagated across identical bodies).
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s", on)
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThing.h"
#include "engine/NHitLocations_CHitLocation.h"

namespace {
void EmitCHitLocationDeletingDestructor(NHitLocations::CHitLocation* p)
{
    p->~CHitLocation();
}
}
