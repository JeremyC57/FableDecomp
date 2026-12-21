// NUISystem::CMesh::SetAnimationIndex -- store the argument in AnimationIndex (+0x19C); `ret 4`
// Leaf: ?SetAnimationIndex@CMesh@NUISystem@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550BC0, 11 bytes, virtual (thiscall); reached only through the vftable.
// Identity (LF21, LF21_CMESH_1; GEN3 vftable_slot route): retail vftable 0x01249F9C (RTTI .?AVCMesh@NUISystem@@, COL offset 0) slot 146 holds
//   this body; Ego_r.pdb and FableWin.pdb both put ?SetAnimationIndex@CMesh@NUISystem@@ at that slot of CMesh's vftable (two PDB name sets).
//   Layout: engine/NUISystem_CMesh.h (Ego_r.pdb minus 0x30, the landed ctor 0x00550190 / Update 0x00550070 / SetOrientation 0x00550BE0).
// Was the shared stand-in ?Set@T@@QAEXH@Z over a local model (group-1 collision).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CMesh.h"
namespace NUISystem {
void CMesh::SetAnimationIndex(unsigned long value)
{
    AnimationIndex = value;
}
}
