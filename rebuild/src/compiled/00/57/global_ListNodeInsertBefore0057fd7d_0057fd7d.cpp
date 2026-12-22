// std::list<CHeroMarriageInfo>::insert(iterator position, const CHeroMarriageInfo& x) -- STLport 4.6 _list.h
// Leaf: ?insert@?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAE?AU?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@2@U32@ABVCHeroMarriageInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057FD7D; size-optimised TU.
// Identity: creates the node with list<CHeroMarriageInfo>::_M_create_node 0x0057F4E3 and links it before the position; reached from
//   list<CHeroMarriageInfo>::push_back 0x0058056F.
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include <new>
#include "engine/CHeroMarriageInfo.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)

template std::_List_iterator<CHeroMarriageInfo, std::_Nonconst_traits<CHeroMarriageInfo> > std::list<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::insert(std::_List_iterator<CHeroMarriageInfo, std::_Nonconst_traits<CHeroMarriageInfo> >, const CHeroMarriageInfo&);
