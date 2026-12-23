// CVectorCompare_BestForTargeting::GetCompareValueForPoint(const C3DVector& point) -- the targeting score of a point: offset from AnchorPos (flattened to XY when CompareInXYPlane), squared length, normalised, scored
// Leaf: ?GetCompareValueForPoint@CVectorCompare_BestForTargeting@@QBEMABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F9660, length 130 bytes, `ret 4`.
// Callees: CVectorCompare_BestForTargeting::GetCompareValue(float sqrDist, float angleDot) @ 0x007F9480 (`ret 8`).
// Float pool: 0.0f @ 0x0122DEDC, 1e-4f @ 0x0129BA3C, 1.0f @ 0x0122DED8.
// Shape: the squared length is kept in the dead `point` argument slot (`fst [esp+4]`) and pushed from there as a dword.
// The body is the shared header's inline definition, which the target sort rows (0x0080AD90 and the others) expand too.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_BODIES
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_LENGTH_HELPER
#include <math.h>
#include "engine/C3DVector.h"
#include "engine/CVectorCompare_BestForTargeting.h"

namespace {
// Fidelity: scaffolding, not retail. Its address is taken so that the compiler writes the inline member out. Internal to this TU, never called.
typedef float (CVectorCompare_BestForTargeting::*ScoreFn)(const C3DVector&) const;
ScoreFn EmitGetCompareValueForPoint() { return &CVectorCompare_BestForTargeting::GetCompareValueForPoint; }
}
