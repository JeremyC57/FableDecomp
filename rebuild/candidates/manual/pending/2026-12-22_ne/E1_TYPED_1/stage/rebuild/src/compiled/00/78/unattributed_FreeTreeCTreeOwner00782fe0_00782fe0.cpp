// std::_Rb_tree::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing: recurse right, destroy the value, free the node, continue left
// Leaf: ?_M_erase@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00782FE0, 59 bytes, recursive.
// Type: Both PDBs: CTCBoastingCrowdControl's member HeroCrowdThings. The constructor 0x007837C0 and Shutdown 0x007832B0 clear that member through
//   this address. _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ?FreeTree_CTreeOwner_00782fe0@CTreeOwner_00782fe0@@QAEXPAUSNode@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "stlport/fable_map.h"
#include "engine/CIntelligentPointer.h"
class CThing;

template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing > >, std::_Select1st<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > > >::_M_erase(std::_Rb_tree_node<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > >*);
