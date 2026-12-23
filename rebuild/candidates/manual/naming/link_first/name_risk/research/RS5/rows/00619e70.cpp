// __thiscall std::map<long, class CRegion, struct std::less<long>, class std::allocator<struct std::pair<long const, class CRegion>>>::~map<long, class CRegion, struct std::less<long>, class std::allocator<struct std::pair<long const, class CRegion>>>(void)
// Leaf: ??1?$map@JVCRegion@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619E70
// Name: calls the landed _M_erase of this tree at 006196d0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x006196D0 + pair order. Was ??1CRetailTree_erase006196d0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x006196D0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/CRegion.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<long, CRegion, std::less<long >, std::allocator<std::pair<long const, CRegion > > >::~map();
