// C3DMeshObject::C3DMeshObject(const C3DMeshInfo*, const C3DVector&, const CRightHandedSet&, float) -- CBase(), empty Mesh pointer, Scale, then SetMesh + SetPositionMatrix
// Leaf: ??0C3DMeshObject@@QAE@PBVC3DMeshInfo@@ABVC3DVector@@ABVCRightHandedSet@@M@Z
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ??0C3DMeshObject@@QAE@PBVC3DMeshInfo@@ABVC3DVector@@ABVCRightHandedSet@@M@Z (the mesh info is a const
//   pointer, as SetMesh's); engine/C3DMeshObject.h declares no such constructor (only the default one), so the row-local model is respelled (NF533-1:
//   a parameter qualifier). Was self ??0C3DMeshObject@@QAE@PAVC3DMeshInfo@@ABVC3DVector@@ABVCRightHandedSet@@M@Z.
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
class C3DMeshInfo;
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Up, Forward; };
class CMatrix3x4 { public: float m[12]; };

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

struct CCountedPointer {
    void* m_pObject;                       // +0
    void* m_pCount;                        // +4
    CCountedPointer() : m_pObject(0), m_pCount(0) { }
};

class C3DMeshObject : public CBaseClass { public:
    C3DMeshInfo*    MeshInfo;              // +0x4
    CCountedPointer Mesh;                  // +0x8
    CMatrix3x4      PositionMatrix;        // +0x10
    bool            InversePositionMatrixSetup; // +0x40
    CMatrix3x4      InversePositionMatrix; // +0x44
    float           Scale;                 // +0x74

    C3DMeshObject(const C3DMeshInfo* pMeshInfo, const C3DVector& position, const CRightHandedSet& orientation, float scale);
    virtual ~C3DMeshObject();                                                                          // 0x004C3200: gives Mesh back
    void SetMesh(const C3DMeshInfo* pMeshInfo);                                                        // 0x00A36010
    void SetPositionMatrix(const C3DVector& position, const CRightHandedSet& orientation, float scale); // 0x00A357B0
};

C3DMeshObject::C3DMeshObject(const C3DMeshInfo* pMeshInfo, const C3DVector& position, const CRightHandedSet& orientation, float scale)
    : CBaseClass(), Mesh(), InversePositionMatrixSetup(false), Scale(scale)
{
    SetMesh(pMeshInfo);
    SetPositionMatrix(position, orientation, scale);
}