// CIPhysicsFacesSegmentBase::GetCollidedWithTriangles(const CPhysicsMesh* mesh, float radius, const C3DVector& from, const C3DVector& to, vector<long>& triangles) const -- one search over the segment tree: grow the stamp table (0x013D2D48, resize 0x004428F0) to the number of triangles of the mesh, count the search identifier up and collect the candidates (virtual slot 4)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A86EA0, length 91 bytes.
// Leaf: ?GetCollidedWithTriangles@CIPhysicsFacesSegmentBase@@QBEXPBVCPhysicsMesh@@MABVC3DVector@@1AAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Shape: `this` in esi, `sar ecx,2 ; cmp ecx,eax ; jae`, the stamp incremented between the argument loads, `ret 14h`.
// Name (2026-12-24): signature of both PDBs; the class comes from engine/CIPhysicsFacesSegmentBase.h.
#define FABLE_RETAIL_CIPHYSICSFACESSEGMENTBASE_LASTSEARCH
#include "engine/CIPhysicsFacesSegmentBase.h"
class CPhysicsMesh { public: long GetNoTriangles() const; };   // 0x00A6C560

void CIPhysicsFacesSegmentBase::GetCollidedWithTriangles(const CPhysicsMesh* mesh, float radius, const C3DVector& from, const C3DVector& to, std::vector<long>& triangles) const
{
    long count = mesh->GetNoTriangles();
    if (LastSearchIndex.size() < (unsigned long)count)
        LastSearchIndex.resize(count, LastSearchIdentifier);
    ++LastSearchIdentifier;
    GetPossibleCollisionSet(radius, from, to, triangles);
}
