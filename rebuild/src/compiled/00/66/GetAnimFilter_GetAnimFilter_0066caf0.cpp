// CRegionMinimap::GetRegionMinimapTexture() -- the texture of the region's map (RegionMinimapTexture, +0x34).
// Leaf: ?GetRegionMinimapTexture@CRegionMinimap@@QAEPAVCTexture@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066CAF0. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CREGIONMINIMAP_GETREGIONMINIMAPTEXTURE_DECL
#include "engine/CRegionMinimap.h"

CTexture* CRegionMinimap::GetRegionMinimapTexture()
{
    return reinterpret_cast<CTexture*>(RegionMinimapTexture);       // the header keeps the member as bytes
}
