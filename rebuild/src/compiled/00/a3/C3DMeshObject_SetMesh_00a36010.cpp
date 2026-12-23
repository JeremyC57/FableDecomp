// C3DMeshObject::SetMesh(C3DMeshInfo*) -- stores the mesh info and takes its counted mesh-stats pointer (assigned from the by-value result, which is then released)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A36010, length 128 bytes.
// Leaf: ?SetMesh@C3DMeshObject@@QAEXPBVC3DMeshInfo@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Callees: 0x00A25530 C3DMeshInfo::GetMeshStats() (CCountedPointer<const C3DMeshStats> by hidden pointer into
// an 8-byte frame temporary), the counted block's destroy thunk (`call [info+4]`, data in ecx) and 0x00BFE9BC
// operator delete for the block when its count reaches zero.
// Layout (PDB C3DMeshObject): MeshInfo +4, Mesh (CCountedPointer: Data +8, Info +0xc).
// Shape: `Mesh = MeshInfo->GetMeshStats()`-style assignment through the landed CCountedPointer::operator=
// (0x00754F10 shape, inlined: both source fields read before the block compare) followed by the temporary's
// inline destructor (count decremented in place and re-read from the frame slot, block re-read for delete).
// Naming (NF489 sr489): self ?SetMesh@C3DMeshObject@@QAEXPAVC3DMeshInfo@@@Z -> ?SetMesh@C3DMeshObject@@QAEXPBVC3DMeshInfo@@@Z (cv_add p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the release copy equals the landed row (const C3DMeshStats 0x004C1B20)
#include "engine/CCountedPointer.h"
void __cdecl operator delete(void* p);                   // 0x00BFE9BC


class C3DMeshStats;
class C3DMeshInfo { public:
public:
    CCountedPointer<C3DMeshStats const> GetMeshStats() const;   // 0x00A25530
};

class C3DMeshObject { public:
    virtual void v00();
    C3DMeshInfo*                         MeshInfo;       // +0x04
    CCountedPointer<const C3DMeshStats>  Mesh;           // +0x08
    void SetMesh(const C3DMeshInfo* meshInfo);
};

void C3DMeshObject::SetMesh(const C3DMeshInfo* meshInfo)
{
    MeshInfo = const_cast<C3DMeshInfo*>(meshInfo);   // NF489: the PDB parameter is const, the PDB member (struct_layouts_egor) is not
    Mesh = meshInfo->GetMeshStats();
}