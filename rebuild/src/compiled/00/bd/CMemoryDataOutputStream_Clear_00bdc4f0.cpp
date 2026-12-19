// CEngineLandscapeMap::CloseStaticMap() -- clear the landscape map, then forget its static-map file-block manager
// Leaf: ?CloseStaticMap@CEngineLandscapeMap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDC4F0, thiscall.
// Identity: Ego_r.pdb (0x009B5CB0) and FableWin.pdb (0x02CC7590) ?CloseStaticMap@CEngineLandscapeMap@@QAEXXZ; the one caller,
//   CEngineMap::CloseStaticMap (0x00B3EF40), calls it on the map's landscape at +0 just before the detail cache's CloseStaticMap.
// Callees: CEngineLandscapeMap::Clear() @ 0x00BDC450 (Ego_r / FableWin ?Clear@CEngineLandscapeMap@@QAEXXZ).
// Layout: engine/CEngineLandscapeMap.h (FileBlockManager +0x20).
#define FABLE_RETAIL_CENGINELANDSCAPEMAP_CLOSESTATICMAP
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CEngineLandscapeMap.h"

void CEngineLandscapeMap::CloseStaticMap()
{
    Clear();
    FileBlockManager = 0;
}
