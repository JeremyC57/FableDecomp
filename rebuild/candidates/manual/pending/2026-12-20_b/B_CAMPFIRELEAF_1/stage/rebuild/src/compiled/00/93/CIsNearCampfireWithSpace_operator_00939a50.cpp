// CIsNearCampfireWithSpace::operator()(const CThingObject&) const -- true for an action-point object (property 0x4000) within DistanceSq of FromPos whose user-action-point component is free
// Leaf: ??RCIsNearCampfireWithSpace@@QBE_NABVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00939A50, length 145 bytes.
// Callees: the thing's virtual type-flags getter (slot 48, +0xc0), CThing::GetPos @ 0x004C73D0, CVectorMap<ETCInterfaceType,
// CTCBase*>::LowerBound (const) @ 0x004365B0, CTCUserActionPointBase::IsActionPointFree @ 0x007FEBF0.
// Identity: Ego_r.pdb 0x0095CEA0 / FableWin.pdb 0x02B7A940 ??RCIsNearCampfireWithSpace@@QBE_NABVCThingObject@@@Z (const CThingObject&); the
//   row-local spelling ??RCIsNearCampfireWithSpace@@QBE_NPAVCThing@@@Z (CThing*) is withdrawn (B3, 2026-12-20).
// TU: both PDBs list this function in one object with its caller GetPBestLeafThing<CIsNearCampfireWithSpace,...> 0x00939AF0 and that
//   template's caller CAIStateGroup_SitRoundCampfire::GetPNearCampfire 0x009395F0, so the unit owned by 0x009395F0 produces it; it is
//   included below with no code of its own (the Option S thin-row pattern, as 0x0093B640). The row-local models and body are withdrawn
//   for the unit's shared-header body (the committed 0x0093AB70 unit's). The unit's copy is the one this row grades.
#include "../src/compiled/00/93/CAIStateGroupSitRoundCampfire_GetPNearCampfire_009395f0.cpp"
