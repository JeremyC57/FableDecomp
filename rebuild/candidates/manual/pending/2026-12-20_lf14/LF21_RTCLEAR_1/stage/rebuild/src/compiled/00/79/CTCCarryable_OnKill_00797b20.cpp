// std::_Rb_tree<...>::clear() of the map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00797840 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAVCThingCreatureBase@@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@U?$_Select1st@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@3@U?$less@PAVCThingCreatureBase@@@3@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00797B20, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, CX1_RTREECLEAR_1 / B_RTREECLEAR_2 form): the tree type is the proven callee's: 0x00797840 is STLport _M_erase of map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo>,
//   the CTCUnholyPower per-creature map (Ego_r.pdb; sandwich: map::map 0x00797A60 agree_std and 0x00797E30 agree_pdb). Exe call xrefs of that _M_erase show one 51-byte clear body only (this row), so this is the tree's own clear (a lone
//   clear body over a proven callee needs no pair order). No PDB name set holds STLport tree instance names: best-evidence name
//   (descriptive_names.tsv line, basis one-source:callee-tree).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (the NF178b opt-in) leaves _M_erase declared only, so the TU calls the owner row 0x00797840
//   instead of emitting a pick-any copy (without it the copy differs: the PerCreatureInfo destructor is declared out of line here).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ADDANDCOPYTC
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#include "stlport/fable_map.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCUnholyPower.h"

template void std::_Rb_tree<CThingCreatureBase*, std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo>, std::_Select1st<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo> >, std::less<CThingCreatureBase*>, std::allocator<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo> > >::clear();
