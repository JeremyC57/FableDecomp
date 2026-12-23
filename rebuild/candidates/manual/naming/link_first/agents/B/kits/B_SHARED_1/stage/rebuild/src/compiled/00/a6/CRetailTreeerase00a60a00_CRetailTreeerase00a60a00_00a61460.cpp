// std::_Rb_tree of std::map<CWideString, CChecksumCacheFile::CEntry>::~_Rb_tree() -- STLport 4.6 _tree.h ~_Rb_tree(): clear(), then the base frees the header node
// Leaf: ??1?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A61460; unreferenced in retail (no call, no data).
// Identity: it calls 0x00A60A00, the _M_erase of the tree of std::map<CWideString, CChecksumCacheFile::CEntry> (landed 0x00A60A00, map::clear 0x00A61210 and _Rb_tree::clear 0x00A61400).
// Order (ruling RC1): the twin 0x00A61770 has the same body and the same callee; the lower one is the tree's destructor, the higher one the container's. Best-guess name
//   (descriptive_names.tsv line, basis one-source:callee-tree).
// Was a shared stand-in name (~CRetailTree_erase00a60a00).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00A60A00
#include "engine/CChecksumCacheFile.h"

template std::_Rb_tree<CWideString, std::pair<const CWideString, CChecksumCacheFile::CEntry>, std::_Select1st<std::pair<const CWideString, CChecksumCacheFile::CEntry> >, std::less<CWideString>, std::allocator<std::pair<const CWideString, CChecksumCacheFile::CEntry> > >::~_Rb_tree();
