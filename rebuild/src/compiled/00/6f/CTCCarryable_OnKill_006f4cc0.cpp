// std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x006F4C20 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@_KU?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Select1st@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F4CC0, 51 bytes.
// Type: that of the landed callee 0x006F4C20. No other clear() in Fable.exe calls this _M_erase; one clear alone is the tree's. STLport instances are
//   in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/CCombatantInfo.h"

template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo >, std::_Select1st<std::pair<unsigned __int64 const, CCombatantInfo > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo > > >::clear();
