// CPhysicsMeshObject::CPhysicsMeshObject(const CIVCountedPointer<const CPhysicsMesh>& mesh, const C3DVector& position, const CRightHandedSet& orientation, float scale) -- base and empty Mesh, then `Mesh = mesh` (release/add-ref) and SetPositionMatrix
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A12CC0, length 95 bytes.
// Identity: Ego_r.pdb CPhysicsMeshObject (Mesh +4, PositionMatrix +8, Scale +0x38, OO_Scale +0x3C);
// vtable 0x0125D084 (rtti-vtables.tsv).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, the old mesh's virtual release (slot 1),
// CPhysicsMeshObject::SetPositionMatrix(const C3DVector&, const CRightHandedSet&, float) @ 0x00A114B0.
// Shape: the counted pointer is default-constructed (zero store after the vtable store) and then
// ASSIGNED in the body: its inline operator= re-reads the member, skips equal pointers, releases
// the old pointee (kept in ecx) and clears the member, then stores the new pointer and add-refs it
// (`inc [eax+4]`). `ret 10h` = four arguments.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/004a1cb0/respell/00a12cc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
// Flags: /O2 /Oy /W3
// Leaf: ??0CPhysicsMeshObject@@QAE@ABV?$CIVCountedPointer@$$CBVCPhysicsMesh@@@@ABVC3DVector@@ABVCRightHandedSet@@M@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_MESH_OBJECT_POSITION_CTOR_PASS31
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_SETPOSITIONMATRIX
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
CPhysicsMeshObject::CPhysicsMeshObject(const CIVCountedPointer<const CPhysicsMesh>& mesh,
                                       const C3DVector& position,const CRightHandedSet& axes,float scale)
{
    Mesh = mesh;
    SetPositionMatrix(position, axes, scale);
}
