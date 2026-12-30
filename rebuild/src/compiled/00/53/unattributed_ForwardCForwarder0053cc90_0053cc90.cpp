// Leaf: ??$__copy_ptrs@PAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@PAV12@@std@@YIPAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@0@PAV10@00ABU__false_type@0@@Z

#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
#pragma optimize("s", on)
typedef std::map<unsigned long, NUISystem::CUIState> CStateMap;
extern template CStateMap* __fastcall std::__copy(CStateMap*, CStateMap*, CStateMap*, const std::random_access_iterator_tag&, int*);   // 0x0053CC38
template CStateMap* __fastcall std::__copy_ptrs(CStateMap*, CStateMap*, CStateMap*, const std::__false_type&);
