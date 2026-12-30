// Leaf: ??4?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAEAAV01@ABV01@@Z
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CUIState; }
typedef std::map<unsigned long, NUISystem::CUIState> CUIStateMap;
namespace {
void ReferenceAssign(CUIStateMap* a, const CUIStateMap* b)     // Fidelity: scaffolding, not retail: makes the compiler write the implicit assignment
{
    a->CUIStateMap::operator=(*b);
}
void (*const s_reference)(CUIStateMap*, const CUIStateMap*) = ReferenceAssign;
}
