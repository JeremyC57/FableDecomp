// CContainmentVolume::IsContainingSphere(const C3DVector& centre, float radius) const -- wraps the sphere in a CIsContainingSphere and runs the plane test
// Leaf: ?IsContainingSphere@CContainmentVolume@@QBE_NABVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A75460, 49 bytes (+ int3 padding), `ret 8`.
// Callee: CContainmentVolume::IsContaining<CIsContainingSphere> @ 0x00A75790 (private member template).
// Name: Ego_r.pdb, FableWin.pdb. Position: between IsContainingPoint 0x00A75430 and LoadBinary 0x00A754E0.
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#define FABLE_RETAIL_CCONTAINMENTVOLUME_ISCONTAININGSPHERE
#include "engine/CContainmentVolume.h"
#include "engine/C3DVector.h"

// Ego_r.pdb: CIsContainingSphere { C3DVector Point; float Radius; }, 16 bytes. No shared header has it.
class CIsContainingSphere {
public:
    C3DVector Point;
    float Radius;
    CIsContainingSphere(const C3DVector& point, float radius) : Point(point), Radius(radius) { }
};

bool CContainmentVolume::IsContainingSphere(const C3DVector& centre, float radius) const
{
    return IsContaining(CIsContainingSphere(centre, radius));
}
