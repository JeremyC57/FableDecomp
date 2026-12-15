// CThingSearchTools::GetPBestThing<CFilter_Bind3<CThingFilter_IsNot, CThingFilter_IsNot, CThingFilter_HasScriptName >, CThingCompare_Nearest, CThing>(const CFilter_Bind3<CThingFilter_IsNot, CThingFilter_IsNot, CThingFilter_HasScriptName >&, const CThingCompare_Nearest&, CThing**) const -- nearest scan-visible thing passing all three bound filters
// Leaf: ??$GetPBestThing@V?$CFilter_Bind3@VCThingFilter_IsNot@@V1@VCThingFilter_HasScriptName@@@@VCThingCompare_Nearest@@VCThing@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind3@VCThingFilter_IsNot@@V1@VCThingFilter_HasScriptName@@@@ABVCThingCompare_Nearest@@PAPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009223A0, 153 bytes (`ret 0Ch`).
// Callees: PeekClassList() 0x0049C770, CThingFilter_IsNot::operator() 0x006A76A0 (twice), CThingFilter_HasScriptName::operator() 0x006A7E30,
//   CThingCompare_Nearest::operator()<CThing> 0x004A8D80.
// Identity: Ego_r.pdb / FableWin.pdb ??$GetPBestThing@V?$CFilter_Bind3@VCThingFilter_IsNot@@V1@VCThingFilter_HasScriptName@@@@..@CThingSearchTools@@QBE_N..@Z,
//   the public const member template (engine/CThingSearchTools.h, retail branch, FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY).
// TU (PLAN3 o09): both PDBs list this instance in ai_state_group_follow_thing.obj with its only caller CAIStateGroup_MinionWalkToMarker::Update
//   0x00922010 (Ego_r 0x009453D0 / 0x009450A0, FableWin 0x02C380D0 / 0x02C374C0), so the instance is produced by that translation unit,
//   included below with no code of its own (the Option S thin-row pattern, as 0x008AC7A0); the row-local CThing / list / filter models and
//   body are withdrawn for the unit's header body. The unit's copy is the one this row grades.
#include "../src/compiled/00/92/CAIStateGroupMinionWalkToMarker_Update_00922010.cpp"
