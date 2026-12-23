// __thiscall std::_Rb_tree<class CCharString, struct std::pair<class CCharString const, class std::vector<unsigned long, class std::allocator<unsigned long>>>, struct std::_Select1st<struct std::pair<class CCharString const, class std::vector<unsigned long, class std::allocator<unsigned long>>>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class std::vector<unsigned long, class std::allocator<unsigned long>>>>>::~_Rb_tree<class CCharString, struct std::pair<class CCharString const, class std::vector<unsigned long, class std::allocator<unsigned long>>>, struct std::_Select1st<struct std::pair<class CCharString const, class std::vector<unsigned long, class std::allocator<unsigned long>>>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class std::vector<unsigned long, class std::allocator<unsigned long>>>>>(void)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$vector@KV?$allocator@K@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$vector@KV?$allocator@K@std@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$vector@KV?$allocator@K@std@@@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D4330
// Name: the landed insert_unique 009d4380 of this tree lies between its rows.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x009D3E80 + pair order. Was ??1CRetailTree_erase009d3e80@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x009D3E80 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<CCharString, std::pair<CCharString const, std::vector<unsigned long, std::allocator<unsigned long > > >, std::_Select1st<std::pair<CCharString const, std::vector<unsigned long, std::allocator<unsigned long > > > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, std::vector<unsigned long, std::allocator<unsigned long > > > > >::~_Rb_tree();
