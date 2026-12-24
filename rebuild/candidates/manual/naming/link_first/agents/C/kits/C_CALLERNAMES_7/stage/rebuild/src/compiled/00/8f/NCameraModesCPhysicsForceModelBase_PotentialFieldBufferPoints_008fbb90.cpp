// Flags: /d2inlT370
// NCameraModes::CPhysicsForceModelBase::PotentialFieldBufferPoints(const C3DVector& pos, const list<C3DVector>& points, float strength, float radius) const -- the gradient of the summed potential field of the buffer points at pos, by forward differences over the four sample offsets (pos itself and one 0.1 step along each axis)
// Leaf: ?PotentialFieldBufferPoints@CPhysicsForceModelBase@NCameraModes@@IBE?AVC3DVector@@ABV3@ABV?$list@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@MM@Z
// TU: Option S thin row: the source of 0x008FADB0 holds the text and emits the copy; cm_sc_physics_force_base.obj.
#include "../src/compiled/00/8f/NCameraModesCPhysicsForceModelBase_DoGroundEvasion_008fadb0.cpp"
