// std::_Rb_tree<...>::~_Rb_tree() of the map<CWideString, CChecksumCacheFile::CEntry> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00A60A00 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A61460, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_18, ruling R-B1-2): the tree type is the proven callee's: 0x00A60A00 is STLport _M_erase of map<CWideString, CChecksumCacheFile::CEntry> (CChecksumCacheFile::Entries, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00A61460 and 0x00A61770 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) PDB name sets: FableWin.pdb (a Dinkumware build) holds the ~map spelling (the same mangled name as STLport's container destructor)
//   but no STLport ??1?$_Rb_tree, and its addresses do not order retail's; (b) $MAP has no name at either address; (c) retail neighbours
//   are not decisive: 0x00A61460 sits among this tree's members (between two insert_unique bodies 0x00A61360 / 0x00A614B0), after the tree's paired clear bodies 0x00A61210 / 0x00A61400; 0x00A61770 directly follows a container constructor whose identity is a stand-in (0x00A61730 ??0_Rb_tree_T_node0x34_00a61730, the 0x34-byte node of this tree: map::map or _Rb_tree::_Rb_tree unproven). None decides, so R-B1-2 step 3's best guess applies: lower address = ~_Rb_tree,
//   higher = ~map (consistent with the neighbours, not proven by them).
//   Best-evidence name (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00a60a00@@QAE@XZ over a local node model, shared with 0x00A61770 (group-1 collision).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "engine/CChecksumCacheFile.h"

template std::_Rb_tree<CWideString, std::pair<CWideString const, CChecksumCacheFile::CEntry>, std::_Select1st<std::pair<CWideString const, CChecksumCacheFile::CEntry> >, std::less<CWideString>, std::allocator<std::pair<CWideString const, CChecksumCacheFile::CEntry> > >::~_Rb_tree();

