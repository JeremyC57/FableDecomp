// CLandscapePatchTesselator::GetSizeOfVertex() -- the size of one bridge vertex, 24 bytes
// Leaf: ?GetSizeOfVertex@CLandscapePatchTesselator@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6C980, slot 3 of the class table 0x012A2B3C.
// Identity: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CLANDSCAPEPATCHTESSELATOR
#include "engine/CLandscapePatchTesselator.h"

long CLandscapePatchTesselator::GetSizeOfVertex()
{
    return sizeof(CTVertexLandscapeBackground);
}
