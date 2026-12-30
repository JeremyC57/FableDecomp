// Leaf: ??4CMapInfo@@QAEAAV0@ABV0@@Z
// CMapInfo::operator=(const CMapInfo&) -- memberwise world-map entry assignment.
// Retail00513BF0 length202; strings99EFB0; block destructionBFE9BC.
// Layout: engine/CMapInfo.h. The compiler writes the function (implicit member-wise assignment).
#include "rebuild_abi.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CMapInfo.h"

namespace {
CMapInfo& ReferenceAssign(CMapInfo& to, const CMapInfo& from)         // Fidelity: scaffolding, not retail: makes the compiler write the implicit operator=
{
    return to = from;
}
CMapInfo& (*const s_reference)(CMapInfo&, const CMapInfo&) = ReferenceAssign;
}
