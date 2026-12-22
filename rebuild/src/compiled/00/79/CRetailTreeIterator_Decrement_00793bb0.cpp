// std map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00793BB0, 79 bytes.
// Identity: the landed row 0x00797F40 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CTCUnholyPower.h"
template std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo >, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo > > >& std::_Rb_tree_iterator<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo >, std::_Nonconst_traits<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo > > >::operator--();
