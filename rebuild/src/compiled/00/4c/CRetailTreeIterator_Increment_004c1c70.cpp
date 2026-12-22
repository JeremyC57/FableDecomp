// std map<void*, CRGBColour> tree -- STLport 4.6 _tree.h iterator pre-increment (_Rb_global::_M_increment expanded)
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@QAXVCRGBColour@@@std@@U?$_Nonconst_traits@U?$pair@QAXVCRGBColour@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C1C70, 62 bytes.
// Identity: the landed row 0x004C4D50 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_iterator<std::pair<void* const, CRGBColour >, std::_Nonconst_traits<std::pair<void* const, CRGBColour > > >& std::_Rb_tree_iterator<std::pair<void* const, CRGBColour >, std::_Nonconst_traits<std::pair<void* const, CRGBColour > > >::operator++();
