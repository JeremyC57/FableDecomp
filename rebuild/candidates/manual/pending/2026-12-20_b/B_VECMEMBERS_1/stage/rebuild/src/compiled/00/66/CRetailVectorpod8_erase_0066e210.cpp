// std::vector<CRegionMinimap::RegionMinimapCellData>::erase(iterator first, iterator last) -- move the tail down with the counted copy, set the finish, return first
// Leaf: ?erase@?$vector@URegionMinimapCellData@CRegionMinimap@@V?$allocator@URegionMinimapCellData@CRegionMinimap@@@std@@@std@@QAEPAURegionMinimapCellData@CRegionMinimap@@PAU34@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066E210, 59 bytes, thiscall `ret 8`.
// Identity: called by std::vector<CRegionMinimap::RegionMinimapCellData>::resize(n) 0x0066E6D0, which fixes the element.
// Form: the STLport 4.6 text of stlport/fable_containers.h, explicitly instantiated, as the landed 0x00515C20.
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CREGIONMINIMAP
#define FABLE_RETAIL_CREGIONMINIMAP_POPULATE
#include "engine/CThingFilter_None.h"
#include "engine/CRegionMinimap.h"
template CRegionMinimap::RegionMinimapCellData* std::vector<CRegionMinimap::RegionMinimapCellData >::erase(CRegionMinimap::RegionMinimapCellData*, CRegionMinimap::RegionMinimapCellData*);
