// __thiscall std::map<unsigned __int64, unsigned __int64, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, unsigned __int64>>>::~map<unsigned __int64, unsigned __int64, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, unsigned __int64>>>(void)
// Leaf: ??1?$map@_K_KU?$less@_K@std@@V?$allocator@U?$pair@$$CB_K_K@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00529EE0
// Name: calls the landed _M_erase of this tree at 00527950.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00527950 + pair order. Was ??1CRetailTree_erase00527950@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00527950 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<unsigned __int64, unsigned __int64, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, unsigned __int64 > > >::~map();
