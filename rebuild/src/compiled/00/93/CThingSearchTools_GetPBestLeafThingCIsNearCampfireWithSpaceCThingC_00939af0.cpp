// CThingSearchTools::GetPBestLeafThing<CIsNearCampfireWithSpace, CThingCompare_Nearest, CThingObject>(const CIsNearCampfireWithSpace&, const CThingCompare_Nearest&, CThingObject**) const -- nearest scan-visible object of the object type list passing the campfire filter
// Leaf: ??$GetPBestLeafThing@VCIsNearCampfireWithSpace@@VCThingCompare_Nearest@@VCThingObject@@@CThingSearchTools@@QBE_NABVCIsNearCampfireWithSpace@@ABVCThingCompare_Nearest@@PAPAVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00939AF0, length 116 bytes (`ret 0Ch`).
// Callees: PeekTypeList(long) 0x0049C780, CIsNearCampfireWithSpace::operator() 0x00939A50, CThingCompare_Nearest::operator()<CThingObject> 0x00916B10.
// Identity: Ego_r.pdb 0x0095CF70 / FableWin.pdb 0x02B7A7E0, the public const member template (engine/CThingSearchTools.h,
//   FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF body). The row-local CThingSearchToolsMethods spelling (non-const, QAE) is withdrawn (B3, 2026-12-20).
// Label check: the row label once said CIsFreeHopscotchBoard; the called filter 0x00939A50 is CIsNearCampfireWithSpace::operator().
// TU: both PDBs list this instance in one object with its only caller CAIStateGroup_SitRoundCampfire::GetPNearCampfire 0x009395F0 and
//   the filter 0x00939A50, so the unit owned by 0x009395F0 produces it; it is included below with no code of its own (the Option S
//   thin-row pattern, as 0x0093B640). The unit's copy is the one this row grades.
#include "../src/compiled/00/93/CAIStateGroupSitRoundCampfire_GetPNearCampfire_009395f0.cpp"
