// CThingSearchTools::GetAllThings<CThing, std::list<const CThing*>, CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>>(const Filter&, Container&) const -- append every thing that the scans include and the filter accepts
// Leaf: ??$GetAllThings@VCThing@@V?$list@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@V?$CThingFilter_HasTCOfLeafType@VCTCActionUseScriptedHook@@@@@CThingSearchTools@@QBEXABV?$CThingFilter_HasTCOfLeafType@VCTCActionUseScriptedHook@@@@AAV?$list@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00618E60, 133 bytes, `ret 8`. PeekClassList 0x0049C770, the scan test, the type mask of CThing (0), the filter 0x00518DC0, push_back on the list.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Three callers: 0x005FE840 (at 0x005FED00), 0x0064DD9A (0x0064DECA), 0x0082AFA0 (0x0082B261).
// Thin row of 0x0064DD9A CDrawMiniMap::UpdateRegionExitNames: the file holds the copy.
#include "../src/compiled/00/64/NPlayerGuiCDrawMiniMap_UpdateRegionExitNames_0064dd9a.cpp"
