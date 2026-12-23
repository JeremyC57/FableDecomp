// std map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@2@@std@@_N@2@ABU?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00797D70.
// Identity: the landed row 0x00797F40 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCUNHOLYPOWER_CREATURE_MAP_PUBLIC
#include "engine/CTCUnholyPower.h"
typedef CTCUnholyPower::MapOfCreaturesToPerCreatureInfo::value_type TValue;
typedef std::_Rb_tree<CThingCreatureBase*, TValue, std::_Select1st<TValue>, std::less<CThingCreatureBase*>, std::allocator<TValue> > TTree;
template std::pair<TTree::iterator, bool> TTree::insert_unique(const TValue&);
