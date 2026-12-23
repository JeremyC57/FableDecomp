// __thiscall std::map<class CWideString, struct CChecksumCacheFile::CEntry, struct std::less<class CWideString>, class std::allocator<struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>>>::~map<class CWideString, struct CChecksumCacheFile::CEntry, struct std::less<class CWideString>, class std::allocator<struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>>>(void)
// Leaf: ??1?$map@VCWideString@@UCEntry@CChecksumCacheFile@@U?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A61770
// Name: calls the landed _M_erase of this tree at 00a60a00.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00A60A00 + pair order. Was ??1CRetailTree_erase00a60a00@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00A60A00 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "engine/CChecksumCacheFile.h"
#include "stlport/fable_map.h"

template std::map<CWideString, CChecksumCacheFile::CEntry, std::less<CWideString >, std::allocator<std::pair<CWideString const, CChecksumCacheFile::CEntry > > >::~map();
