// Leaf: ??A?$map@PAVCComponent@NUISystem@@JU?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAEAAJABQAVCComponent@NUISystem@@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }
namespace std {
template long& map<NUISystem::CComponent*,long >::operator[](NUISystem::CComponent* const&);
}
