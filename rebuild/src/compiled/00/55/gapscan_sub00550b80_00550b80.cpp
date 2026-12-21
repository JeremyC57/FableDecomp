// NUISystem::CMesh::GetMeshIndex -- return MeshIndex (+0x15C)
// Leaf: ?GetMeshIndex@CMesh@NUISystem@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550B80, 7 bytes, virtual (thiscall); reached only through the vftable.
// Identity (LF21, LF21_CMESH_1; GEN3 vftable_slot route): retail vftable 0x01249F9C (RTTI .?AVCMesh@NUISystem@@, COL offset 0) slot 142 holds
//   this body; Ego_r.pdb and FableWin.pdb both put ?GetMeshIndex@CMesh@NUISystem@@UAEKXZ at that slot of CMesh's vftable (two PDB name sets).
//   Layout: engine/NUISystem_CMesh.h (the setter twin 0x00550B90 SetMeshIndex stores the same field).
// Was the generated link-only stand-in ?NUISystem_CMesh_GetIntMember_00550b80@T@@QAEHXZ (GEN_B02; its descriptive_names line is deleted).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CMesh.h"
namespace NUISystem {
unsigned long CMesh::GetMeshIndex()
{
    return MeshIndex;
}
}
