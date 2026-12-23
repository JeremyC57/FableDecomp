// std::map<CWideString, CChecksumCacheFile::CEntry>::~map() -- STLport 4.6 _map.h: the implicit destructor, ~_Rb_tree expanded (clear, free the header node)
// Leaf: ??1?$map@VCWideString@@UCEntry@CChecksumCacheFile@@U?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A61770; unreferenced in retail (no call, no data).
// Identity: it calls 0x00A60A00, the _M_erase of the tree of std::map<CWideString, CChecksumCacheFile::CEntry> (landed 0x00A60A00, map::clear 0x00A61210 and _Rb_tree::clear 0x00A61400).
// Order (ruling RC1): the twin 0x00A61460 has the same body and the same callee; the lower one is the tree's destructor, the higher one the container's. FableWin.pdb has the name.
// Was a shared stand-in name (~CRetailTree_erase00a60a00).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00A60A00
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "engine/CChecksumCacheFile.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<CWideString, CChecksumCacheFile::CEntry>::~map();
