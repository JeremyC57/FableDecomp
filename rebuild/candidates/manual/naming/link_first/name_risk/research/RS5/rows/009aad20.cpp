// void __thiscall std::map<class CCharString, class NBankFileManager::CContainedBank, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class NBankFileManager::CContainedBank>>>::clear(void)
// Leaf: ?clear@?$map@VCCharString@@VCContainedBank@NBankFileManager@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCContainedBank@NBankFileManager@@@std@@@5@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AAD20
// Name: ~CBankFileManager calls it; the landed _M_lower_bound 009aad60 / insert_unique 009ab870 of this tree lie between its rows; the other clear of this tree is 009aaca0 (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x009AA880 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x009AA880 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template void std::map<CCharString, NBankFileManager::CContainedBank, std::less<CCharString >, std::allocator<std::pair<CCharString const, NBankFileManager::CContainedBank > > >::clear();
