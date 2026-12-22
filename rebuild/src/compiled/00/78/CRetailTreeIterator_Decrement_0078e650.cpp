// std map<CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078E650, 79 bytes.
// Identity: the landed row 0x00792C40 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CTCDivineWrath.h"
template std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo >, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo > > >& std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo >, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo > > >::operator--();
