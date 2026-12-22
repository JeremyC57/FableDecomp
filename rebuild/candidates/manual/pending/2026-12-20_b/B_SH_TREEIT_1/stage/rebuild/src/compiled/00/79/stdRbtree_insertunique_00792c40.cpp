// std map<CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo> tree -- STLport 4.6 _tree.c insert_unique(iterator, const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@2@@2@U32@ABU?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00792C40.
// Identity: the landed row 0x007934F0 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCDIVINEWRATH_CREATURE_MAP_PUBLIC
#include "engine/CTCDivineWrath.h"
typedef CTCDivineWrath::MapOfCreaturesToPerCreatureInfo::value_type TValue;
typedef std::_Rb_tree<CThingCreatureBase*, TValue, std::_Select1st<TValue>, std::less<CThingCreatureBase*>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(TTree::iterator, const TValue&);
