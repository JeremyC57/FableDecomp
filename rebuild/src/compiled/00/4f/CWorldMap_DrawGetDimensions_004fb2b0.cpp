// Leaf: ?DrawGetDimensions@CWorldMap@@UBE?AVC2DBoxI@@XZ
// CWorldMap::DrawGetDimensions @ 0x004fb2b0
// FABLE_RETAIL_C2DBOXI + FABLE_RETAIL_C2DBOXI_COPY: the memberwise user copy constructor (FableWin.pdb ??0C2DBoxI@@QAE@ABV0@@Z), the
// form the landed CWorldMap.cpp row 0x004FC4D0 returns its box through; with the implicit copy VC7.1 copies through esi (36 v 30 bytes).
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#include "engine/C2DBoxI.h"

class CWorldMap {
public:
    virtual C2DBoxI DrawGetDimensions() const;
};

// Naming (N3 S1_LV3): Ego_r + FableWin ?DrawGetDimensions@CWorldMap@@UBE?AVC2DBoxI@@XZ (the CIDrawWorldMap virtual, const, returning
// the map box by value through the hidden return pointer). `this` is the CIDrawWorldMap view (+0x04 in CWorldMap, engine/CWorldMap.h),
// so the box at +0x58 is CWorldMap::Area (+0x5C in the retail branch of the shared header).
C2DBoxI CWorldMap::DrawGetDimensions() const
{
    return *reinterpret_cast<const C2DBoxI*>(reinterpret_cast<const char*>(this) + 0x58);
}