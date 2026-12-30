// CTCSoundAtmosphereVillage::`scalar deleting destructor'(unsigned int) -- destroys the component; frees it when bit 0 is set
// Leaf: ??_GCTCSoundAtmosphereVillage@@UAEPAXI@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004DCE88, 28 bytes.
// Callees: ~CTCSoundAtmosphere 0x004DB47D (the destructor of this class is implicit and expanded), operator delete 0x00BFE9BC.
// Both classes: engine/CTCSoundAtmosphere.h, 0x14 and 0x1C bytes. The helper at the end makes one object.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCSoundAtmosphere.h"

// Fidelity: scaffolding, not retail: makes one component, so that the compiler writes the constructor (row 0x004DCE57), the class table 0x0124111C
// and with it this function.
namespace {
void* MakeOne(CThing& thing)
{
    return new CTCSoundAtmosphereVillage(thing);
}
}
