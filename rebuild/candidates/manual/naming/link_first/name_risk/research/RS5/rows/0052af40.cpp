// __thiscall std::map<unsigned __int64, struct std::pair<class CCharString, class CWideString>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, struct std::pair<class CCharString, class CWideString>>>>::~map<unsigned __int64, struct std::pair<class CCharString, class CWideString>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, struct std::pair<class CCharString, class CWideString>>>>(void)
// Leaf: ??1?$map@_KU?$pair@VCCharString@@VCWideString@@@std@@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052AF40
// Name: calls the landed _M_erase of this tree at 005286d0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x005286D0 + pair order. Was ??1CRetailTree_erase005286d0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x005286D0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::map<unsigned __int64, std::pair<CCharString, CWideString >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, std::pair<CCharString, CWideString > > > >::~map();
