// std map<long, std::pair<long, long>> tree -- STLport 4.6 _tree.c insert_unique(iterator, const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJU?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJU?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJU?$pair@JJ@std@@@std@@@2@@2@U32@ABU?$pair@$$CBJU?$pair@JJ@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00617D50.
// Identity: the landed row 0x00618DE0 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"
template std::_Rb_tree_iterator<std::pair<long const, std::pair<long, long> >, std::_Nonconst_traits<std::pair<long const, std::pair<long, long> > > > std::_Rb_tree<long, std::pair<long const, std::pair<long, long> >, std::_Select1st<std::pair<long const, std::pair<long, long> > >, std::less<long >, std::allocator<std::pair<long const, std::pair<long, long> > > >::insert_unique(std::_Rb_tree_iterator<std::pair<long const, std::pair<long, long> >, std::_Nonconst_traits<std::pair<long const, std::pair<long, long> > > >, const std::pair<long const, std::pair<long, long> >&);
