// std set<void*> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@PAXPAXU?$_Identity@PAX@std@@U?$less@PAX@2@V?$allocator@PAX@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@PAXU?$_Nonconst_traits@PAX@std@@@std@@_N@2@ABQAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00835560.
// Identity: calls the iterator operator-- 0x00835010; type as in the row of that iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
template std::pair<std::_Rb_tree_iterator<void*, std::_Nonconst_traits<void*> >, bool> std::_Rb_tree<void*, void*, std::_Identity<void*>, std::less<void*>, std::allocator<void*> >::insert_unique(void* const&);
