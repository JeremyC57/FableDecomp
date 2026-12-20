// std::map<CWideString, CChecksumCacheFile::CEntry>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00A60A00 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@VCWideString@@UCEntry@CChecksumCacheFile@@U?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A61770, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_18, ruling R-B1-2): map<CWideString, CChecksumCacheFile::CEntry> (CChecksumCacheFile::Entries, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x00A60A00. Byte-identical twin
//   of 0x00A61460. Order: no check decides (see 0x00A61460); R-B1-2 step 3 best guess, higher address = the container destructor (spelling in FableWin.pdb's name set: no descriptive line, A log 2643;
//   the order doubt is on the twin's line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00a60a00@@QAE@XZ over a local node model, shared with 0x00A61460 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "engine/CChecksumCacheFile.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<CWideString, CChecksumCacheFile::CEntry>::~map();

