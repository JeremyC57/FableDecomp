// std::list<CHeroMarriageInfo>::_M_create_node(const CHeroMarriageInfo& x) -- STLport 4.6 _list.h
// Leaf: ?_M_create_node@?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@IAEPAU?$_List_node@VCHeroMarriageInfo@@@2@ABVCHeroMarriageInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F4E3; size-optimised TU.
// Identity: a node is 0x20 bytes, 8 + sizeof(CHeroMarriageInfo) (24, Ego_r.pdb); the value at +8 is copied with CHeroMarriageInfo's copy
//   constructor 0x0057A3A2. Called by list<CHeroMarriageInfo>::insert 0x0057FD7D.
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR
#define FABLE_RETAIL_STLP_LIST
#include <new>
#include "engine/CHeroMarriageInfo.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)

template std::_List_node<CHeroMarriageInfo>* std::list<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::_M_create_node(const CHeroMarriageInfo&);
