// C3DBoundingSphere::AccurateBuildFromPoints(const C3DVector*, long, float) -- refine the fast sphere: step the centre toward the farthest point with a halving step until it drops below the accuracy, keeping the best centre/radius
//   (FastBuildFromPoints has the text of its own row 0x00ADD690; it reads this only through ecx, so VC7.1's same-TU callee analysis keeps `this` in ecx across the call, as retail); the inner
//   search is a 4x hand-unrolled do/while under `count >= 4` plus a remainder loop with one `float d` per outer iteration (d
//   homes in the dead `count` argument slot); the outer loop is `if (step > accuracy) do { ... } while (step > accuracy)` with the
//   centre step written out in BOTH arms of the best-radius test and `step *= 0.75` (double) only in the else arm; bestCenter is
//   copied memberwise.
// Leaf: ?AccurateBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@JM@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_FASTBUILD
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_ACCURATEBUILD
#include "engine/C3DVector.h"
#include "engine/C3DBoundingSphere.h"
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
// Fidelity: same-TU strong definition of 0x00ADD690 (retail TU-mate, lib_3d_bounding_sphere.obj); as an inline function VC7.1 does not
// use its register set and `this` moves to esi.
void C3DBoundingSphere::FastBuildFromPoints(const C3DVector* points, long count)
{
    C3DVector min_coords(0.0f, 0.0f, 0.0f);
    C3DVector max_coords(0.0f, 0.0f, 0.0f);
    for (long p = 0; p < count; ++p) {
        const C3DVector& position = points[p];
        min_coords.X = min_coords.X < position.X ? min_coords.X : position.X;
        min_coords.Y = min_coords.Y < position.Y ? min_coords.Y : position.Y;
        min_coords.Z = min_coords.Z < position.Z ? min_coords.Z : position.Z;
        max_coords.X = max_coords.X > position.X ? max_coords.X : position.X;
        max_coords.Y = max_coords.Y > position.Y ? max_coords.Y : position.Y;
        max_coords.Z = max_coords.Z > position.Z ? max_coords.Z : position.Z;
    }
    Center = C3DVector((min_coords.X + max_coords.X) * 0.5f,
                       (min_coords.Y + max_coords.Y) * 0.5f,
                       (min_coords.Z + max_coords.Z) * 0.5f);
    float max_sqr_radius = 0.0f;
    for (unsigned long p = 0; p < count; ++p) {
        const C3DVector& position = points[p];
        float sqr_radius = (position - Center).GetSquaredMagnitude();
        if (max_sqr_radius < sqr_radius)
            max_sqr_radius = sqr_radius;
    }
    Radius = GFRoot(max_sqr_radius);
}
void C3DBoundingSphere::AccurateBuildFromPoints(const C3DVector* points, long count, float accuracy)
{
    FastBuildFromPoints(points, count);
    if (count == 0)
        return;
    float bestRadiusSquared = 1e30f;
    C3DVector bestCenter;
    bestCenter.X = Center.X;
    bestCenter.Y = Center.Y;
    bestCenter.Z = Center.Z;
    float step = 0.25f;
    if (step > accuracy) do {
        float d;
        float farthest = 0.0f;
        unsigned long farthestIndex = 0;
        unsigned long i = 0;
        if (count >= 4) {
            do {
                d = (points[i] - Center).GetSquaredMagnitude();
                if (d > farthest) { farthest = d; farthestIndex = i; }
                d = (points[i + 1] - Center).GetSquaredMagnitude();
                if (d > farthest) { farthest = d; farthestIndex = i + 1; }
                d = (points[i + 2] - Center).GetSquaredMagnitude();
                if (d > farthest) { farthest = d; farthestIndex = i + 2; }
                d = (points[i + 3] - Center).GetSquaredMagnitude();
                if (d > farthest) { farthest = d; farthestIndex = i + 3; }
                i += 4;
            } while (i < (unsigned long)(count - 3));
        }
        for (; i < (unsigned long)count; ++i) {
            d = (points[i] - Center).GetSquaredMagnitude();
            if (d > farthest) { farthest = d; farthestIndex = i; }
        }
        if (farthest < bestRadiusSquared) {
            bestRadiusSquared = farthest;
            bestCenter = Center;
            Center += (points[farthestIndex] - Center) * step;
        } else {
            Center += (points[farthestIndex] - Center) * step;
            step *= 0.75;
        }
    } while (step > accuracy);
    Center = bestCenter;
    Radius = (float)sqrt(bestRadiusSquared);
}
