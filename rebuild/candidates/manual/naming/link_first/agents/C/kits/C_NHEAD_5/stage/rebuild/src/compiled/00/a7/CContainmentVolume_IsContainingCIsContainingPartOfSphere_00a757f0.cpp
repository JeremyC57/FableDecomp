// CContainmentVolume::IsContaining<CIsContainingPartOfSphere>(const CIsContainingPartOfSphere& test) const -- true when the sphere's centre lies more than Radius inside every containment plane
// Leaf: ??$IsContaining@VCIsContainingPartOfSphere@@@CContainmentVolume@@ABE_NABVCIsContainingPartOfSphere@@@Z
// The names stand as in the callers: this body asks for the whole sphere inside (`> Radius`), 0x00A75790 (`> -Radius`) only for an overlap.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A757F0, 84 bytes (+ int3 padding), `ret 4`. No callees.
// Name: Ego_r.pdb, FableWin.pdb (private).
// Body: IsContaining<TTest> stands in engine/CContainmentVolume.h; this file has the test and the instance.
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CALCULATE_PASS32
#define FABLE_RETAIL_CCONTAINMENTVOLUME_ISCONTAINING_BODY   // the loop itself
#include "engine/CContainmentVolume.h"
#include "engine/CPlane.h"

// Ego_r.pdb: CIsContainingPartOfSphere { C3DVector Point; float Radius; }, 16 bytes. No shared header has it.
class CIsContainingPartOfSphere {
public:
    C3DVector Point;
    float Radius;
    bool operator()(const CPlane& plane) const { return plane.GetShortestDistanceFromPoint(Point) > Radius; }
};

template bool CContainmentVolume::IsContaining<CIsContainingPartOfSphere>(const CIsContainingPartOfSphere& test) const;
