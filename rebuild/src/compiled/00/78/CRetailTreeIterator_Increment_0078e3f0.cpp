// std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo>, std::_Nonconst_traits<...> >::operator++() --
// STLport _tree.h pre-increment: _M_node = _Rb_global<bool>::_M_increment(_M_node) (inlined); return *this.
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078E3F0, 62 bytes, thiscall: the iterator operator++ of CTCDivineWrath's
//   map<CThingCreatureBase*, PerCreatureInfo> (LastFrameCreaturesHit), called out of line from CTCDivineWrath::FrameUpdate.
// Name: STLport 4.6 _tree.h iterator operator++ spelling (library-descriptive); reloc_bindings binds it here (witness 0x00792C40
//   insert_unique). Account B's name fix acctB_b12b. Respelt from the multi-address stand-in ?Increment@CRetailTreeIterator@@QAEAAU1@XZ
//   onto stlport/fable_map.h's out-of-line operator++ (FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE, NF58) and engine/CTCDivineWrath.h.
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CTCDivineWrath.h"
template std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo>, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo> > >&
    std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo>, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo> > >::operator++();
