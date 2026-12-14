// Leaf: ??A?$map@W4EClothingSuitPart@@JU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@QAEAAJABW4EClothingSuitPart@@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"

template long& std::map<EClothingSuitPart,long>::operator[](const EClothingSuitPart&);
