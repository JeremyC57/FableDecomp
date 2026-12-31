// CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float radius, const C3DVector& from, const C3DVector& to, std::vector<long>& faces) const -- add each of the leaf's triangle indices not yet stamped in this query to the result, stamping them
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A86E20, length 115 bytes (+ int3 padding), `ret 10h`.
// Leaf: ?GetPossibleCollisionSet@CPhysicsFacesSegmentLeaf@@MBEXMABVC3DVector@@0AAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Name: both PDBs (protected virtual const, slot 4 of the vtable 0x0129DEA4; a leaf ignores the query volume). The classes come from engine/CPhysicsFacesSegmentLeaf.h
//   and engine/CIPhysicsFacesSegmentBase.h: the search number 0x013D2D44 is LastSearchIdentifier, the table of stamps 0x013D2D48 is LastSearchIndex.
// Callee: vector<long>::_M_insert_overflow 0x00440990. The unsigned short index is widened for push_back's const long& in the dead `faces` argument slot.
#define FABLE_RETAIL_CIPHYSICSFACESSEGMENTBASE_LASTSEARCH
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_FACE_LEAF_CTOR_PASS33
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/C3DVector.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline void std::allocator<long>::deallocate(long* p, unsigned int) { if (p) free(p); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

void CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float radius, const C3DVector& from, const C3DVector& to, std::vector<long>& faces) const
{
    long count = TriangleListIndex.size();
    for (long i = 0; i < count; ++i) {
        unsigned short index = TriangleListIndex[i];
        if (LastSearchIndex[index] != LastSearchIdentifier) {
            LastSearchIndex[index] = LastSearchIdentifier;
            faces.push_back(index);
        }
    }
}
