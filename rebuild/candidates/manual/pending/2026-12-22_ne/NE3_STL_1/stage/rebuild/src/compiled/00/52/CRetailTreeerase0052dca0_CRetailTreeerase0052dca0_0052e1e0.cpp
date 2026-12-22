// std::set<NUISystem::EEvent>::~set() -- clear, free the head node (the tree destructor, expanded)
// Leaf: ??1?$set@W4EEvent@NUISystem@@U?$less@W4EEvent@NUISystem@@@std@@V?$allocator@W4EEvent@NUISystem@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052E1E0.
// Identity: callee 0x0052DCA0 is landed _M_erase of _Rb_tree<NUISystem::EEvent,...,_Identity>; ??_GCObserver 0x0052E2F0 calls it for the set EventsToObserve.
// Form of the landed 0x0079F450. The lower body of the pair, 0x0052E050, is ~_Rb_tree.
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NUISystem_enums.h"
template std::set<NUISystem::EEvent>::~set();
