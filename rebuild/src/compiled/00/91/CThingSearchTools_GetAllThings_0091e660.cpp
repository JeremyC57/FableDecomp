// CThingSearchTools::GetAllThings<const CThing, std::vector<const CThing*>, (anonymous namespace)::CThingFilter_IsRegionNode>(const CThingFilter_IsRegionNode& filter_func,
//   std::vector<const CThing*>& things) const -- append every scan-visible thing that has the region exit (filter Exit set) or region entrance component
// Leaf: ??$GetAllThings@$$CBVCThing@@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@VCThingFilter_IsRegionNode@?A0x
// Retail: Fable.exe (TLC, VC7.1) @ 0x0091E660, 147 bytes (+ int3 padding to 160), thiscall, `ret 8`.
// Callees: PeekClassList() 0x0049C770, vector<const CThing*>::_M_insert_overflow 0x0049C370.
// Identity (agent BEH67, run uLR; PRIORITY beh67): Ego_r.pdb 0x00941F10 + FableWin.pdb 0x02C14DA0 (FableWin ai_state_group_minion_leave_region.obj, after
//   ?Update@CAIStateGroup_MinionLeaveRegion@@MAEXXZ 0x02C149D0); the filter is in that TU's anonymous namespace (?A0x70b12cb6 in both PDBs; each compile
//   names its own hash, the leaf matches by prefix). Was ??$GetAllThings@VCThing@@U?$CResultVector@PAVCThing@@@@UCThingFilter_HasEitherTC@@@CThingSearchToolsMethods@@...
//   (a made-up method class, result vector and filter with row-local CThing / list models).
// TU: the instance of engine/CThingSearchTools.h's ALLTHINGSBODY + _EGOD body that 0x0091E4B0 (CAIStateGroup_MinionLeaveRegion::Update) calls; a TU-local
//   filter makes it emittable only from that TU, included below with no code of its own (Option S: one retail compiland, the 0x007441A0 / 0x0073FCB0 form).
#include "../src/compiled/00/91/CAIStateGroupMinionLeaveRegion_Update_0091e4b0.cpp"
