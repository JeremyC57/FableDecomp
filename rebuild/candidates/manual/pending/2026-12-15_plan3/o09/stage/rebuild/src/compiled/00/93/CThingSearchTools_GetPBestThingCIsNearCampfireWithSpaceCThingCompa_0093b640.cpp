// CThingSearchTools::GetPBestThing<CIsNearCampfireWithSpace, CThingCompare_Nearest, CThingObject>(const CIsNearCampfireWithSpace&, const CThingCompare_Nearest&, CThingObject**) const -- nearest scan-visible object passing the campfire filter
// Leaf: ??$GetPBestThing@VCIsNearCampfireWithSpace@@VCThingCompare_Nearest@@VCThingObject@@@CThingSearchTools@@QBE_NABVCIsNearCampfireWithSpace@@ABVCThingCompare_Nearest@@PAPAVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093B640, 137 bytes (`ret 0Ch`).
// Callees: PeekClassList() 0x0049C770, CIsNearCampfireWithSpace::operator() 0x00939A50, CThingCompare_Nearest::operator()<CThingObject> 0x00916B10.
// Identity: Ego_r.pdb / FableWin.pdb ??$GetPBestThing@VCIsNearCampfireWithSpace@@VCThingCompare_Nearest@@VCThingObject@@@CThingSearchTools@@QBE_N..@Z,
//   the public const member template (engine/CThingSearchTools.h, retail branch, FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY).
// TU (PLAN3 o09): both PDBs list this instance in ai_state_group_bandit_sit_round_campfire.obj with its only caller
//   CAIStateGroup_BanditSitRoundCampfire::GetPNearCampfire 0x0093AB70 (Ego_r 0x0095EC10 / 0x0095E1D0, FableWin 0x02B7FC40 / 0x02B7EBB0), so
//   the instance is produced by that translation unit, included below with no code of its own (the Option S thin-row pattern, as
//   0x008AC7A0); the row-local models and body are withdrawn for the unit's header body. The unit's copy is the one this row grades.
// Name fix (PLAN3 o09): the filter call (+0x59, retail 0x00939A50) is the PDB spelling Ego_r.pdb / FableWin.pdb
//   ??RCIsNearCampfireWithSpace@@QBE_NABVCThingObject@@@Z (const CThingObject&), was the row-local ??RCIsNearCampfireWithSpace@@QBE_NPBVCThing@@@Z.
#include "../src/compiled/00/93/CAIStateGroupBanditSitRoundCampfire_GetPNearCampfire_0093ab70.cpp"
