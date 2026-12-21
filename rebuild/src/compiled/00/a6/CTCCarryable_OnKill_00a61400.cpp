// std::_Rb_tree<...>::clear() of the map<CWideString, CChecksumCacheFile::CEntry> tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00A60A00 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A61400, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREECLEAR_8; re-based by B1c, B_RTREECLEAR_8_2): the tree type is the proven callee's: 0x00A60A00 is STLport _M_erase of map<CWideString, CChecksumCacheFile::CEntry> (CChecksumCacheFile::Entries, Ego_r.pdb; see that
//   row). Retail holds two byte-identical clear bodies over that callee, 0x00A61210 and 0x00A61400 (no identical-code folding): the container's
//   clear (STLport's inline forwarder to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order (A batch-3 ruling (1), tree-member run): 0x00A61400 directly follows _Rb_tree::insert_unique 0x00A61360 (agree_std) of this same
//   instantiation (retail function order; the next body up, 0x00A61440, is an unrowed wrapper over _M_lower_bound 0x00A609C0), so it is the tree's
//   own _Rb_tree::clear; 0x00A61210 (neighbours: stand-in _Rb_tree ctor 0x00A611D0, unrowed wrapper 0x00A61250) is then the container's clear.
//   No other container over this tree: the PDB name sets, the census and the Ego_r layouts hold only map<CWideString, CEntry>
//   (CChecksumCacheFile::Entries); no multimap / set / sole-member class. No PDB name set holds an STLport clear; $MAP has no name.
//   (Replaces the R-B1-4 one-bound-pair guess, which ruling (1) does not accept as a witness.) Best-evidence name (descriptive_names.tsv line).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision, 38 bodies on B_LIST).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "engine/CChecksumCacheFile.h"

template void std::_Rb_tree<CWideString, std::pair<CWideString const, CChecksumCacheFile::CEntry>, std::_Select1st<std::pair<CWideString const, CChecksumCacheFile::CEntry> >, std::less<CWideString>, std::allocator<std::pair<CWideString const, CChecksumCacheFile::CEntry> > >::clear();

