// NHitLocations::CPhysicalPrimitiveCylinder::GetCylinderBaseAndTop(const CThing&, C3DVector&, C3DVector&) const -- the axis of the cylinder at its place in the world
// Leaf: ?GetCylinderBaseAndTop@CPhysicalPrimitiveCylinder@NHitLocations@@QBEXABVCThing@@AAVC3DVector@@1@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008158D0, 460 bytes.
// Name and access: both PDBs. Callees: CTCPhysicsBase::GetRHSet through slot 72, CDefString::operator== 0x005B3440,
//   CDefStringTable::GetString 0x009D49B0, CTCGraphicAppearance::GetDummyObject 0x004C08C0. GetCylinderHeight is expanded here.
// Without a dummy object the axis goes up from the base of the mesh; with one it goes up from the dummy object.
// Thin row: the file of 0x00816410 has the body. That function needs it in its own source file, and both stand in one file in retail.
#include "../src/compiled/00/81/NHitLocationsCPhysicalPrimitiveCylinder_GetClosestPointToPos2D_00816410.cpp"
