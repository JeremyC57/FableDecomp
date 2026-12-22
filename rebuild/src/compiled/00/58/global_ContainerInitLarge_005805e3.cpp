// std::_Rb_tree<CCharString, std::pair<const CCharString, CTCHeroStats::MirroredCriminalStatus>, ...>::_Rb_tree(const less&, const allocator&) -- STLport 4.6 _tree.h constructor: the header node by the base constructor, node count 0, then _M_empty_initialize
// Leaf: ??0?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@@std@@QAE@ABU?$less@VCCharString@@@1@ABV?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005805E3, `ret 8`, size-optimised unit.
// Identity: called by map<CCharString, CTCHeroStats::MirroredCriminalStatus>::map() 0x00581114, the map of mirrored criminal statuses of CTCHeroStats.
// Form of the landed 0x004DD19A and 0x004518B7. Was a stand-in with a local node struct.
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
typedef std::_Rb_tree<CCharString, TreeEntry, std::_Select1st<TreeEntry>, std::less<CCharString>, std::allocator<TreeEntry> > Tree;
template std::_Rb_tree<CCharString, TreeEntry, std::_Select1st<TreeEntry>, std::less<CCharString>, std::allocator<TreeEntry> >::_Rb_tree(const std::less<CCharString>&, const std::allocator<TreeEntry>&);
