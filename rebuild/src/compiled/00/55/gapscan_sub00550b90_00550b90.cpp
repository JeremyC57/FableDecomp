// NUISystem::CMesh::SetMeshIndex -- store the argument in MeshIndex (+0x15C); `ret 4`
// Leaf: ?SetMeshIndex@CMesh@NUISystem@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550B90, 11 bytes, virtual (thiscall); reached only through the vftable.
// Identity (LF21, LF21_CMESH_1; GEN3 vftable_slot route): retail vftable 0x01249F9C (RTTI .?AVCMesh@NUISystem@@, COL offset 0) slot 143 holds
//   this body; Ego_r.pdb and FableWin.pdb both put ?SetMeshIndex@CMesh@NUISystem@@ at that slot of CMesh's vftable (two PDB name sets).
//   Layout: engine/NUISystem_CMesh.h (Ego_r.pdb minus 0x30, the landed ctor 0x00550190 / Update 0x00550070 / SetOrientation 0x00550BE0).
// Was the shared stand-in ?Set@T@@QAEXH@Z over a local model (group-1 collision).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CMesh.h"
namespace NUISystem {
void CMesh::SetMeshIndex(unsigned long index)
{
    MeshIndex = index;
}
}
