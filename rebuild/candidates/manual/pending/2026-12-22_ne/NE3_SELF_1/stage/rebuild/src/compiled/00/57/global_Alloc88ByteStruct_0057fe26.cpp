// std::_Rb_tree_base<std::pair<const CCharString, CTCHeroStats::MirroredCriminalStatus>, ...>::_Rb_tree_base(const allocator&) -- STLport 4.6 _tree.h constructor: allocate the header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057FE26, size-optimised unit.
// Identity: the base constructor that the tree constructor 0x005805E3 calls; its node size fits the pair.
// Form of the landed 0x0045106F. Was a stand-in named after the node size.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroStats.h"
typedef std::pair<const CCharString, CTCHeroStats::MirroredCriminalStatus> TreeEntry;
template std::_Rb_tree_base<TreeEntry, std::allocator<TreeEntry> >::_Rb_tree_base(const std::allocator<TreeEntry>&);
