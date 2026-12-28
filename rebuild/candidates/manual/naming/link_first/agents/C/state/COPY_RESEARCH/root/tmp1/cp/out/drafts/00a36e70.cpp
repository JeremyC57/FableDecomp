// C3DMeshObject::C3DMeshObject(const C3DMeshInfo*, const C3DVector&, const CRightHandedSet&, float) -- CBase(), empty Mesh pointer, Scale, then SetMesh + SetPositionMatrix
// Leaf: ??0C3DMeshObject@@QAE@PBVC3DMeshInfo@@ABVC3DVector@@ABVCRightHandedSet@@M@Z
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ??0C3DMeshObject@@QAE@PBVC3DMeshInfo@@ABVC3DVector@@ABVCRightHandedSet@@M@Z (the mesh info is a const
//   pointer, as SetMesh's); declared by engine/C3DMeshObject.h (FABLE_RETAIL_C3DMESHOBJECT_RENDER_CONSTRUCTOR_PASS33). Was self ??0C3DMeshObject@@QAE@PAVC3DMeshInfo@@ABVC3DVector@@ABVCRightHandedSet@@M@Z.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A36E70, oracle length 72 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (landed), C3DMeshObject::SetMesh @ 0x00A36010,
//          C3DMeshObject::SetPositionMatrix @ 0x00A357B0. Vtable 0x01239860 = C3DMeshObject (rtti-vtables.tsv).
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; mov ecx,[esp+8] ; xor eax,eax ; mov [esi],offset vftable ;
//                mov [esi+8],eax ; mov [esi+0Ch],eax ; mov [esi+40h],al ; mov eax,[esp+14h] ; push ecx ; mov ecx,esi ;
//                mov [esi+74h],eax ; call SetMesh ; mov edx,[esp+14h] ; mov eax,[esp+10h] ; mov ecx,[esp+0Ch] ;
//                push edx ; push eax ; push ecx ; mov ecx,esi ; call SetPositionMatrix ; mov eax,esi ; pop esi ; ret 10h
// Layout from the PDB (struct_layouts_egor.tsv, C3DMeshObject = 120 bytes): +4 MeshInfo, +8 Mesh
// (CCountedPointer<C3DMeshStats const>, zeroed by its inline constructor), +0x10 PositionMatrix,
// +0x40 InversePositionMatrixSetup (false), +0x44 InversePositionMatrix, +0x74 Scale. MeshInfo and the
// matrices are left to SetMesh / SetPositionMatrix. The scale is forwarded as the raw 4-byte argument.
// Naming (NF489 sr489): callee ?SetMesh@C3DMeshObject@@QAEXPAVC3DMeshInfo@@@Z -> ?SetMesh@C3DMeshObject@@QAEXPBVC3DMeshInfo@@@Z (cv_add p0; unit with the self 0x00A36010)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DMESHOBJECT_INLINE               // the destructor body: ??_G 0x004C3250
#define FABLE_RETAIL_C3DMESHOBJECT_RENDER_CONSTRUCTOR_PASS33
#define FABLE_RETAIL_C3D_MESH_OBJECT_SET_MESH_PASS33
#define FABLE_RETAIL_C3DMESHOBJECT_SETPOSITIONMATRIX_PASS32
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/C3DMeshObject.h"

namespace {
// Fidelity: scaffolding, not retail: a use of the destructor 0x004C3200, internal to this unit, never called. VC7.1 expands the counted
// pointer's destructor in the deleting destructor 0x004C3250 only when the unit also uses the destructor itself.
void ReferenceMeshObjectDestructor(C3DMeshObject& object)
{
    object.C3DMeshObject::~C3DMeshObject();
}
}

C3DMeshObject::C3DMeshObject(const C3DMeshInfo* pMeshInfo, const C3DVector& position, const CRightHandedSet& orientation, float scale)
    : CBaseClass(), Mesh(), InversePositionMatrixSetup(false), Scale(scale)
{
    SetMesh(pMeshInfo);
    SetPositionMatrix(position, orientation, scale);
}