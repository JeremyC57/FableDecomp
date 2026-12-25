// std::map<CCharString, unsigned long>::clear() -- STLport 4.6: the tree's clear, expanded: erase every node and reset the header
// Leaf: ?clear@?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXXZ
// Pick-any: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXXZ (the tree clear() (home 0x005795C3, a size copy)) is emitted here but not referenced; the copy is the one the landed 0x009CE180 emits (PK_DEBT).
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D31B0, 51 bytes. Callee: _Rb_tree<CCharString, pair<const CCharString, unsigned long> >::_M_erase @ 0x00579435.
// Identity: the tree's own clear() is the size copy 0x005795C3, so this second body is a member of the container; it stands among the CBankFile functions.
//   Name: descriptive as to map against multimap. CBankFile (Ego_r.pdb) has two maps (SymbolIndices, OldSymbolIndices) and one multimap (FilenameIndices) of
//   these types, whose clear() has the same bytes. Nothing calls it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"
template void std::map<CCharString, unsigned long, std::less<CCharString>, std::allocator<std::pair<const CCharString, unsigned long > > >::clear();
