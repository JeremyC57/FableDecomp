// Leaf: ?GetPossibleCollisionSet@CPhysicsFacesSegmentLeaf@@MBEXMABVC3DVector@@0AAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Same protected slot and query globals as the existing owner. The shared
// CArray supplies the count and the STLport vector supplies real growth.
// Flags: /O2 /Oy /W3
// The standalone long push_back owner at 00485FF3 uses size optimization and a frame pointer.
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"

extern unsigned long g_PhysicsFacesQueryStamp;
extern unsigned long* g_PhysicsFacesTriangleStamps;

void CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float radius, const C3DVector& from, const C3DVector& to,
                                                       std::vector<long>& faces) const
{
    long count = TriangleListIndex.size();
    for (long i=0; i<count; ++i) {
        unsigned short index = TriangleListIndex[i];
        if (g_PhysicsFacesTriangleStamps[index] != g_PhysicsFacesQueryStamp) {
            g_PhysicsFacesTriangleStamps[index] = g_PhysicsFacesQueryStamp;
            faces.push_back(index);
        }
    }
}
