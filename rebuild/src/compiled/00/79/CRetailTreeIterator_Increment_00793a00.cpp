// std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo>, std::_Nonconst_traits<...> >::operator++() --
// STLport _tree.h pre-increment: _M_node = _Rb_global<bool>::_M_increment(_M_node) (inlined); return *this.
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00793A00, 62 bytes, thiscall: the iterator operator++ of CTCUnholyPower's
//   map<CThingCreatureBase*, PerCreatureInfo> (LastFrameCreaturesHit), called out of line from CTCUnholyPower::FrameUpdate.
// Name: STLport 4.6 _tree.h iterator operator++ spelling (library-descriptive); reloc_bindings binds it here (witness 0x00797F40
//   insert_unique). Account B's name fix acctB_b12b. Respelt from the multi-address stand-in ?Increment@CRetailTreeIterator@@QAEAAU1@XZ
//   onto stlport/fable_map.h's out-of-line operator++ (FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE, NF58) and engine/CTCUnholyPower.h.
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CTCUnholyPower.h"
template std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo>, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo> > >&
    std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo>, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo> > >::operator++();
