// std::list<NUISystem::CActionParam*>::erase(iterator) -- STLport 4.6 _list.h: unlink the node, free it, return the next
// Leaf: ?erase@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00429AB9, size-optimised unit.
// Identity: called by the proven list<NUISystem::CActionParam*> code 0x0041D1C8.
// Form of the landed 0x0053C7B9. Was a stand-in on a local node struct.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#include "stlport/fable_containers.h"
namespace NUISystem { class CActionParam; }
template std::list<NUISystem::CActionParam*>::iterator std::list<NUISystem::CActionParam*>::erase(std::list<NUISystem::CActionParam*>::iterator);
