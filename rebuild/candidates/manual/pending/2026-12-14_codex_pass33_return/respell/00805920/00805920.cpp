// Flags: /O2 /Oy /W3
// Leaf: ??RCTargetPointFilter_FurtherFromPosThan@?A0x679bfd01@@QBE_NABVCTargetPoint@NPlayerTargeting@@@Z
// FableWin module 262. The original argument is a const NPlayerTargeting::CTargetPoint reference.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "rebuild_abi.h"
#include "engine/CTargetPointFilters.h"

namespace {
// Fidelity: scaffolding, not retail. Take only the address of the inline
// predicate so VC7.1 emits the shared out-of-line member as a pick-any.
typedef bool (CTargetPointFilter_FurtherFromPosThan::*DistanceTest)(const NPlayerTargeting::CTargetPoint&) const;
DistanceTest ReferenceDistanceTest()
{
    return &CTargetPointFilter_FurtherFromPosThan::operator();
}
}
