// std map<CThing*, float> tree -- STLport 4.6 _tree.c insert_unique(iterator, const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@M@std@@U?$_Select1st@U?$pair@QAVCThing@@M@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCThing@@M@std@@U?$_Nonconst_traits@U?$pair@QAVCThing@@M@std@@@2@@2@U32@ABU?$pair@QAVCThing@@M@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E9DE0.
// Identity: the landed row 0x007EA1A0 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"
class CThing;
template std::_Rb_tree_iterator<std::pair<CThing* const, float >, std::_Nonconst_traits<std::pair<CThing* const, float > > > std::_Rb_tree<CThing*, std::pair<CThing* const, float >, std::_Select1st<std::pair<CThing* const, float > >, std::less<CThing* >, std::allocator<std::pair<CThing* const, float > > >::insert_unique(std::_Rb_tree_iterator<std::pair<CThing* const, float >, std::_Nonconst_traits<std::pair<CThing* const, float > > >, const std::pair<CThing* const, float >&);
