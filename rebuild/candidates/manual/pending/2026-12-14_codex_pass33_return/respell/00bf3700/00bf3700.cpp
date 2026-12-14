// Leaf: ?Initialise@CEngineLandscapePatch@@QAEXPAVCEngineLandscapeMap@@JJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CEngineLandscapeMap.h"

// Retail 00BF3700, verified through the final ret 12.
void CEngineLandscapePatch::Initialise(CEngineLandscapeMap* map, long x, long y)
{
    Map = map;
    MapX = static_cast<unsigned short>(x);
    MapY = static_cast<unsigned short>(y);
}
