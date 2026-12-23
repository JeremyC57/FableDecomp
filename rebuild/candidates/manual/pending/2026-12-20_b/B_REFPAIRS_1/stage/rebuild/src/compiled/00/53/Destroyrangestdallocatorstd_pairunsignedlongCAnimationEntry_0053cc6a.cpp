// std::__destroy_aux<std::map<unsigned long, NUISystem::CUIState>*>(first, last, __false_type) -- STLport 4.6: destroy a range of state maps
// Leaf: ??$__destroy_aux@PAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@std@@YIXPAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@0@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CC6A, 27 bytes, __fastcall (first in ecx, last in edx), `ret 4`, size TU; stride 12.
// Identity: the landed vector<map<unsigned long, CUIState> > members 0x0053CD46 (destructor) and 0x0053CD69 (erase) bind this name here. Each element goes through the
//   landed ~_Rb_tree of the map, 0x0042B755. Was the stand-in _Destroy_range_pair (propagated label pair<unsigned long, CAnimationEntry>).
// Form: explicit instantiation of the shared template, as the landed 0x005F939F; the tree destructor is declared only, so it stays the call retail makes.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_map.h"
namespace std {
typedef map<unsigned long, NUISystem::CUIState> TStateMap;
template void __destroy_aux<TStateMap*>(TStateMap*, TStateMap*, const __false_type&);
}
