// Leaf: ??0CNavRegion@@QAE@JJ@Z
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_NAV_REGION_PACK_ID_PASS32
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavRegion.h"

// Inline-budget: keep the original inline constructor selectable as in the
// two navigation callers, with no exported factory or runtime initializer.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
CNavRegion* ConstructRegion(void* storage, long map_index, long internal_index)
{
    return new (storage) CNavRegion(map_index, internal_index);
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
