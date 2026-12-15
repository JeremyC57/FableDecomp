// CThingSearchTools::GetPBestThing<CThingFilter_HasScriptName, CThingCompare_Nearest, CThing>(const CThingFilter_HasScriptName&, const CThingCompare_Nearest&, CThing**) const -- the comparator's best scan-visible thing with the script name
// Leaf: ??$GetPBestThing@VCThingFilter_HasScriptName@@VCThingCompare_Nearest@@VCThing@@@CThingSearchTools@@QBE_NABVCThingFilter_HasScriptName@@ABVCThingCompare_Nearest@@PAPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00922320, 124 bytes (`ret 0Ch`).
// Callees: PeekClassList() 0x0049C770, CThingFilter_HasScriptName::operator() 0x006A7E30, CThingCompare_Nearest::operator()<CThing> 0x004A8D80.
// Identity: Ego_r.pdb / FableWin.pdb ??$GetPBestThing@VCThingFilter_HasScriptName@@VCThingCompare_Nearest@@VCThing@@@CThingSearchTools@@QBE_N..@Z,
//   the public const member template (engine/CThingSearchTools.h, retail branch, FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY).
// TU (PLAN3 o09): both PDBs list this instance in ai_state_group_follow_thing.obj with its callers CAIStateGroup_MinionWalkToMarker::Update
//   0x00922010 and CAIStateGroup_MinionFollowThing::Update 0x00921990 (Ego_r 0x00945350, FableWin 0x02C37D60), so the instance is produced
//   by that translation unit, included below with no code of its own (the Option S thin-row pattern, as 0x008AC7A0); the row-local model
//   and body are withdrawn for the unit's header body. The unit's copy is the one this row grades (object-identical to 0x00921990's).
#include "../src/compiled/00/92/CAIStateGroupMinionWalkToMarker_Update_00922010.cpp"
