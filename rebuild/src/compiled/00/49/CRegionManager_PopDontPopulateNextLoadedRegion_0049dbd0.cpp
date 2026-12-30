// CWorld::PopDontPopulateNextLoadedRegion() -- whether the next region is to stay empty; the answer is given once
// Leaf: ?PopDontPopulateNextLoadedRegion@CWorld@@QAE_NXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0049DBD0, 14 bytes.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_POPULATE
#include "engine/CWorld.h"

bool CWorld::PopDontPopulateNextLoadedRegion()
{
    const bool value = DontPopulateNextLoadedRegion;
    DontPopulateNextLoadedRegion = false;
    return value;
}
