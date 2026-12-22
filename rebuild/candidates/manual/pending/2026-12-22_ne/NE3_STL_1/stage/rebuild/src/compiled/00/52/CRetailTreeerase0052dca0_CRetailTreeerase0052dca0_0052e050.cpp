// std::_Rb_tree<NUISystem::EEvent, NUISystem::EEvent, std::_Identity<NUISystem::EEvent>, ...>::~_Rb_tree() -- clear, free the head node
// Leaf: ??1?$_Rb_tree@W4EEvent@NUISystem@@W412@U?$_Identity@W4EEvent@NUISystem@@@std@@U?$less@W4EEvent@NUISystem@@@4@V?$allocator@W4EEvent@NUISystem@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052E050.
// Identity: lower body of the pair over _M_erase 0x0052DCA0; reached by a jmp in 0x005954AD; the higher body 0x0052E1E0 is ~set.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NUISystem_enums.h"
template std::_Rb_tree<NUISystem::EEvent, NUISystem::EEvent, std::_Identity<NUISystem::EEvent>, std::less<NUISystem::EEvent>, std::allocator<NUISystem::EEvent> >::~_Rb_tree();
