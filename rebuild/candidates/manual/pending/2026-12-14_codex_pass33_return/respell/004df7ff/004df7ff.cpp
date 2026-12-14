// Leaf: ??0?$map@W4EClothingSuitPart@@JU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
#include "engine/EClothingSuitPart.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template std::map<EClothingSuitPart,long>::map();
