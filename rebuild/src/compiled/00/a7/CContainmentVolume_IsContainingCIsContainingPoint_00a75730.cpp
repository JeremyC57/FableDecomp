// CContainmentVolume::IsContaining<CIsContainingPoint>(const CIsContainingPoint& test) const --
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// true when the point lies on the positive side of every containment plane
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A75730, length 86 bytes (+ int3 padding). No callees.
// Float pool: 0.0f @ 0x0122DEDC. PDB: CPlane = { C3DVector Normal; float Distance } (16 bytes),
// CIsContainingPoint = { C3DVector Point }. engine/CContainmentVolume.h (PDB): CPlane*
// ContainmentPlanes +0x04, unsigned long Size +0x08.
// Shape: `Size` is hoisted into ebp, the loop keeps an index in edi and a byte offset in esi
// (0x10 per plane) and re-reads the plane pointer each iteration; the signed distance is
// Z*Nz + Y*Ny + X*Nx - D (each product loads the plane component first, `fld [plane] ; fmul
// [point]`), compared against 0.0f with `test ah,41h ; jne` (= "not greater"); the early false
// exit is `xor al,al`, the true result is the constant hoisted into bl before the loop.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a75730 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??$IsContaining@VCIsContainingPoint@@@CContainmentVolume@@ABE_NABVCIsContainingPoint@@@Z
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

template<class TTest>
bool CContainmentVolume::IsContaining(const TTest& test) const {
    bool contained = true;
    unsigned long i = 0;
    while (contained && i < Size) {
        if (!test(ContainmentPlanes[i]))
            contained = false;
        else
            ++i;
    }
    return contained;
}
template bool CContainmentVolume::IsContaining<CIsContainingPoint>(const CIsContainingPoint&) const;
