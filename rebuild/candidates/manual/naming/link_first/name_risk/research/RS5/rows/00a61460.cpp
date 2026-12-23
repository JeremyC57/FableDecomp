// __thiscall std::_Rb_tree<class CWideString, struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>, struct std::_Select1st<struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>>, struct std::less<class CWideString>, class std::allocator<struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>>>::~_Rb_tree<class CWideString, struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>, struct std::_Select1st<struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>>, struct std::less<class CWideString>, class std::allocator<struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>>>(void)
// Leaf: ??1?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A61460
// Name: calls the landed _M_erase of this tree at 00a60a00.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00A60A00 + pair order. Was ??1CRetailTree_erase00a60a00@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00A60A00 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "engine/CChecksumCacheFile.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<CWideString, std::pair<CWideString const, CChecksumCacheFile::CEntry >, std::_Select1st<std::pair<CWideString const, CChecksumCacheFile::CEntry > >, std::less<CWideString >, std::allocator<std::pair<CWideString const, CChecksumCacheFile::CEntry > > >::~_Rb_tree();
