// CContainmentVolume::IsContainingPoint(const C3DVector& point) const -- wrap the point in a
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// CIsContainingPoint functor and run the plane test
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A75430, length 41 bytes (+ int3 padding).
// Callee: CContainmentVolume::IsContaining<CIsContainingPoint>(const CIsContainingPoint&) @ 0x00A75730.
// PDB: CIsContainingPoint = { C3DVector Point } (12 bytes); the functor is built in a 12-byte
// frame (`sub esp,0Ch`, three dword copies through edx/eax) and passed by address; the bool result
// comes back in al untouched. engine/CContainmentVolume.h (PDB) supplies the layout (unused here
// beyond `this`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a75430 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?IsContainingPoint@CContainmentVolume@@QBE_NABVC3DVector@@@Z
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/CContainmentVolume.h"
#include "engine/CPlane.h"

class CIsContainingPoint {
public:
    CIsContainingPoint(const C3DVector& point) : Point(point) { }
    bool operator()(const CPlane& plane) const {
        return Point.Z * plane.Normal.Z + Point.Y * plane.Normal.Y + Point.X * plane.Normal.X - plane.Distance > 0.0f;
    }
private:
    C3DVector Point;
};

bool CContainmentVolume::IsContainingPoint(const C3DVector& point) const {
    return IsContaining(CIsContainingPoint(point));
}
