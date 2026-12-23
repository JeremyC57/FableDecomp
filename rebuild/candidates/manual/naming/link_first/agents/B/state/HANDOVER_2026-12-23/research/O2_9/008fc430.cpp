// Flags: /d2inlT370
// NCameraModes::CPhysicsForceModelBase::UpdateScan<const CWorldMap>(CPhysicsCollisionPointsObject& points, const CWorldMap& map, const C3DVector& centre, long flags, float radius) -- one frame of the rolling collision scan: for each due latitude ring, drop the oldest sample when full and append the sphere point at this frame's longitude
// Leaf: ??$UpdateScan@$$CBVCWorldMap@@@CPhysicsForceModelBase@NCameraModes@@IAEXAAVCPhysicsCollisionPointsObject@1@ABVCWorldMap@@ABVC3DVector@@JM@Z
// TU: Option S thin row: the text is the header body (FABLE_RETAIL_CPHYSICSFORCEMODELBASE_WORLDMAP_SCAN_BODY); 0x008FADB0 calls it; cm_sc_physics_force_base.obj.
#include "../src/compiled/00/8f/NCameraModesCPhysicsForceModelBase_DoGroundEvasion_008fadb0.cpp"
