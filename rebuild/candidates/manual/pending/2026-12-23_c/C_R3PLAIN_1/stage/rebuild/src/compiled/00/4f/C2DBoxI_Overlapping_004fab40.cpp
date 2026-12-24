// C2DBoxI::Overlapping(const C2DBoxI&) const -- separating-axis overlap test of two integer boxes
// Grade: MATCH
// Leaf: ?Overlapping@C2DBoxI@@QBE_NABV1@@Z
// Shape: the conjunction of the two axis tests; bool, as both PDBs spell it (retail materialises the result in the full eax).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FAB40, 157 bytes, no callees. `ret 4` = one reference.
// Layout as the landed C2DBoxI::ContainsPoint (0x004FAB10): min X/Y +0/+4, max X/Y +8/+0xC.
// Per axis: |centre - other.centre| > halfExtent + other.halfExtent -> no overlap. The halves are
// signed `/ 2` (`cdq ; sub eax,edx ; sar 1`), the absolute value the `cdq ; xor ; sub` intrinsic.
#define FABLE_RETAIL_C2DBOXI_OVERLAPPING_BODY
#define FABLE_RETAIL_TARGET_MAP_AREA_PASS33
#include "engine/C2DBoxI.h"

namespace {
bool EmitOverlapping(const C2DBoxI& box, const C2DBoxI& other)   // emits the body of the class; not a retail function
{
    return box.Overlapping(other);
}
}
