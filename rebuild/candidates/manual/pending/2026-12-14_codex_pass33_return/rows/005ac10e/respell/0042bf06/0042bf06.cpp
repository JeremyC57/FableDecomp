// Copy UI component pointers to a freshly initialized STLport list.
// Leaf: ??0?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@ABV01@@Z
// Flags: /Os
#define FABLE_RETAIL_STLP_LIST_BASE_VISIBLE_NOINLINE
#define FABLE_RETAIL_COMPONENT_LIST_COPY_RANGE_PASS33
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s",on)
#pragma optimize("y",off)
template std::list<NUISystem::CComponent*>::list(const std::list<NUISystem::CComponent*>&);
