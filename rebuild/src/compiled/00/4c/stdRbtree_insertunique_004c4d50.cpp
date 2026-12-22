// std map<void*, CRGBColour> tree -- STLport 4.6 _tree.c insert_unique(iterator, const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@PAXU?$pair@QAXVCRGBColour@@@std@@U?$_Select1st@U?$pair@QAXVCRGBColour@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCRGBColour@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAXVCRGBColour@@@std@@U?$_Nonconst_traits@U?$pair@QAXVCRGBColour@@@std@@@2@@2@U32@ABU?$pair@QAXVCRGBColour@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C4D50.
// Identity: the landed row 0x004C5890 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_iterator<std::pair<void* const, CRGBColour >, std::_Nonconst_traits<std::pair<void* const, CRGBColour > > > std::_Rb_tree<void*, std::pair<void* const, CRGBColour >, std::_Select1st<std::pair<void* const, CRGBColour > >, std::less<void* >, std::allocator<std::pair<void* const, CRGBColour > > >::insert_unique(std::_Rb_tree_iterator<std::pair<void* const, CRGBColour >, std::_Nonconst_traits<std::pair<void* const, CRGBColour > > >, const std::pair<void* const, CRGBColour >&);
