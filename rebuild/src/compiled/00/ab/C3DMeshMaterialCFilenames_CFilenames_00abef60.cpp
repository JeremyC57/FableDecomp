// C3DMeshMaterial::CFilenames::CFilenames() -- the reference count at +4 set to 1, this class's vtable (0x0129EDB4), then the four CCharString members at +8..+0x14 default-constructed (0x0099E4B0)
// Leaf: ??0CFilenames@C3DMeshMaterial@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABEF60, length 52 bytes.
// Callees: CCharString::CCharString @ 0x0099E4B0 (x4). The chunk label "CMapFilenames::CMapFilenames" is propagated; the vtable 0x0129EDB4 is C3DMeshMaterial::CFilenames'.
// Compiler-generated constructor: Ego_r.pdb and FableWin.pdb both flag it compgen=1 (C3DMeshMaterial::CFilenames declares no constructor), so it is a pick-any COMDAT. The base
//   CIVCountedPointeeBase has a constructor of its own, which sets the count before this class's vtable is stored.
// Option S thin row: the landed unit 0x00ABF100 (C3DMeshMaterial::LoadBinary, the same object in Ego_d and FableWin, lib_3d_mesh_material.obj) builds a CFilenames and emits this constructor;
//   it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshMaterial_LoadBinary_00abf100.cpp"
