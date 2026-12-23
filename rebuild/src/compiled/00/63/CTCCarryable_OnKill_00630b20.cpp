// std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x00630A10 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@W4ETableSprites@NUISystem@@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@U?$_Select1st@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@U?$less@W4ETableSprites@NUISystem@@@4@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00630B20, 51 bytes.
// Type: that of the landed callee 0x00630A10. No other clear() in Fable.exe calls this _M_erase; one clear alone is the tree's. STLport instances are
//   in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIDef.h"

template void std::_Rb_tree<NUISystem::ETableSprites, std::pair<NUISystem::ETableSprites const, long >, std::_Select1st<std::pair<NUISystem::ETableSprites const, long > >, std::less<NUISystem::ETableSprites >, std::allocator<std::pair<NUISystem::ETableSprites const, long > > >::clear();
