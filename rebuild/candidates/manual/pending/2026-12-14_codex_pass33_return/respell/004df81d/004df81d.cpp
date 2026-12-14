// Leaf: ??0?$map@PAVCComponent@NUISystem@@JU?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

namespace NUISystem { class CComponent; }
template std::map<NUISystem::CComponent*,long>::map();
