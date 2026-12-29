// C3DBoundingSphere::AccurateBuildFromPoints(const C3DVector*, long, float) -- refine the fast sphere: step the centre toward the farthest point with a step that starts at 0.25 and shrinks to three quarters when the radius got no smaller, until it is not above `error`, keeping the best centre/radius
// Shape: the unit defines FastBuildFromPoints before it, so VC7.1 keeps `this` in ecx across that call, as in Fable.exe; plain loops, which VC7.1 unrolls by four.
// Leaf: ?AccurateBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@JM@Z
#include "../src/compiled/00/ad/C3DBoundingSphere_FastBuildFromPoints_00add690.cpp"
