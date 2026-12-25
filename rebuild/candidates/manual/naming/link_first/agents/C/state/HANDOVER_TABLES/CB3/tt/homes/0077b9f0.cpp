// NGraphicAppearance::CTCGraphicAppearanceStaticMesh::~CTCGraphicAppearanceStaticMesh() -- unless the parent thing is dead the component leaves the thing's graphic appearance; then the base destructors
// Leaf: ??1CTCGraphicAppearanceStaticMesh@NGraphicAppearance@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077B9F0, 55 bytes, thiscall, tail `jmp` to ~CTCBase 0x00686830; it stores the class tables 0x0126AD6C and 0x0126AD50.
// Name: Ego_r.pdb and FableWin.pdb. Callees: CTCGraphicAppearance::UnregisterComponent 0x004C0000, ~CTCBase 0x00686830.
// TU: the file of the constructor 0x0077B9B0 defines the destructor too; that file is included with no code of its own.
#include "../src/compiled/00/77/NGraphicAppearanceCTCGraphicAppearanceStaticMesh_CTCGraphicAppearanceStaticMesh_0077b9b0.cpp"
