// CContainmentVolume::IsContainingPartOfSphere(const C3DVector& point, float radius) const -- wrap the sphere in a CIsContainingPartOfSphere functor and run the partial-overlap plane test
// Leaf: ?IsContainingPartOfSphere@CContainmentVolume@@QBE_NABVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A754A0, length 49 bytes (+ int3 padding).
// Callee: CContainmentVolume::IsContaining<CIsContainingPartOfSphere>(const CIsContainingPartOfSphere&) const @ 0x00A757F0.
#define FABLE_RETAIL_CCONTAINMENTVOLUME_SPHERETESTS
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/CContainmentVolume.h"
#include "engine/C3DVector.h"

// Ego_r.pdb: CIsContainingPartOfSphere { C3DVector Point; float Radius; }, 16 bytes. No shared header has it.
class CIsContainingPartOfSphere {
public:
    C3DVector Point;
    float     Radius;
    CIsContainingPartOfSphere(const C3DVector& point, float radius) : Point(point), Radius(radius) { }
};

bool CContainmentVolume::IsContainingPartOfSphere(const C3DVector& point, float radius) const
{
    return IsContaining(CIsContainingPartOfSphere(point, radius));   // 0x00A757F0
}
