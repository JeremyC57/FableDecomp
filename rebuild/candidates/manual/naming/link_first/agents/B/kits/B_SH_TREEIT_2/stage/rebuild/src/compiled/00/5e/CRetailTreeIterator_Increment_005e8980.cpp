// std map<long, unsigned long> tree -- STLport 4.6 _tree.h iterator pre-increment (_Rb_global::_M_increment expanded)
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBJK@std@@U?$_Nonconst_traits@U?$pair@$$CBJK@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E8980, 62 bytes.
// Identity: the landed row 0x005E93E0 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
template std::_Rb_tree_iterator<std::pair<long const, unsigned long >, std::_Nonconst_traits<std::pair<long const, unsigned long > > >& std::_Rb_tree_iterator<std::pair<long const, unsigned long >, std::_Nonconst_traits<std::pair<long const, unsigned long > > >::operator++();
