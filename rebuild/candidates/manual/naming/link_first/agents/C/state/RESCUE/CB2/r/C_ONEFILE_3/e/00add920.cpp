// C3DBoundingSphere::AccurateBuildFromPoints(const C3DVector*, long, float) -- refine the fast sphere: step the centre toward the farthest point with a halving step until it drops below the accuracy, keeping the best centre/radius
//   reads this only through ecx, so VC7.1's same-TU callee analysis keeps `this` in ecx across the call, as retail); the inner
//   search is a 4x hand-unrolled do/while under `count >= 4` plus a remainder loop with one `float d` per outer iteration (d
//   homes in the dead `count` argument slot); the outer loop is `if (step > accuracy) do { ... } while (step > accuracy)` with the
//   centre step written out in BOTH arms of the best-radius test and `step *= 0.75` (double) only in the else arm; bestCenter is
//   copied memberwise.
// Leaf: ?AccurateBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@JM@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
#include "../src/compiled/00/ad/C3DBoundingSphere_FastBuildFromPoints_00add690.cpp"
