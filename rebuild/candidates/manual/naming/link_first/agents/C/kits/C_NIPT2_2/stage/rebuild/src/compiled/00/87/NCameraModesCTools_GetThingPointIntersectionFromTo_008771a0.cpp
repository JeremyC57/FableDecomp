// NCameraModes::CTools::GetThingPointIntersectionFromTo(const std::vector<const CThing*>& things, const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, const CThing** hitThing, bool useCameraMeshes, ELOSTest test) const -- nearest camera-blocking thing on the segment from->to
// Leaf: ?GetThingPointIntersectionFromTo@CTools@NCameraModes@@QBE_NABV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@ABVC3DVector@@1AAV5@2PAPBVCThing@@_NW4ELOSTest@12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008771A0, length 1264 bytes (`ret 20h`).
// Naming: Ego_r.pdb 0x0085DBB0 / FableWin.pdb ?GetThingPointIntersectionFromTo@CTools@NCameraModes@@QBE_NABV?$vector@PBVCThing@@...
//   _NW4ELOSTest@12@@Z (eight arguments = `ret 20h`; Ego_r orders it between PotentialFieldBufferPoints 0x0085DA60 = retail
//   0x00876E10 and GetStandardThings; the landed IsLineOfSight 0x00877C40 is two functions later). `this` is never read.
// Callees (PDB spellings): C3DVector::AccurateNormalise 0x00A14440; CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const
//   0x004365B0 (CThing::PeekTC<const CTCCameraCollision> key 0xF8 = TCI_CAMERA_COLLISION, PeekTC<const CTCHitLocations> key 0x7F =
//   TCI_HIT_LOCATIONS; both PeekTC instantiations are in FableWin.pdb); CTCCameraCollision::HasCameraPhysicsMeshObject 0x007E3010 /
//   GetCameraPhysicsMeshObject 0x007E30A0 (by value, hidden result); CPhysicsMeshObject::GetPointIntersectionFromTo const 0x00A12450
//   and its dtor 0x00A127D0; CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithFiniteLine const 0x00816AA0 (the 5-byte
//   `jmp` into the non-const 0x008168B0; was bound as @FableImpl_816aa0@4); CThingPhysical::IsThingAbleToComeBetweenCameraAndObservedThing
//   0x006A5AB0; CTCHitLocations::GetBoundingSphere const 0x00815420. The thing-type test reads CThing::GetTypeFlags (inline,
//   ThingTypeFlags +0x6C): bit 1 must be set, bit 3 only passes when the ELOSTest has bit 3.
// Shape: the squared distance is taken from the unnamed `to - from` before the direction local is built (retail keeps the
//   difference on the x87 stack, `fst` x / z to temporaries); a `bool hit` declared before the mesh/hit-location branches gives
//   retail's register map (ebp = from, cc, bl = hit). The bounding-sphere re-test is `if (cc || able) { if (re-test) accept; }
//   else accept;` (an `accept` flag variable shifts the frame by 67 lines); the re-test start point is a named local (computed
//   before the `to - direction * 0.2f` argument); `hit = true` written first in the mesh branch (retail schedules `mov bl,1`
//   between the copies).
// Headers: NCameraModes_CTools.h, CTCCameraCollision.h, CTCHitLocations.h; CThing.h
//   FABLE_RETAIL_CTHING + GetTypeFlags; CThingPhysical.h FABLE_RETAIL_CTHINGPHYSICAL + IsThingAbleToComeBetweenCameraAndObservedThing.
// TU: Option S thin row: this function stands in the unit of 0x00877C40, its retail object file (cm_helper_functions.cpp in FableWin.pdb).
#include "../src/compiled/00/87/NCameraModesCTools_IsLineOfSight_00877c40.cpp"
