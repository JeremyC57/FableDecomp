// void __thiscall std::_Rb_tree<class CCharString, struct std::pair<class CCharString const, bool>, struct std::_Select1st<struct std::pair<class CCharString const, bool>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, bool>>>::clear(void)
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@_N@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007ADAF0
// Name: calls the landed _M_erase of this tree at 007acc50; the other clear of this tree is 007adaf0 (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x007ACC50 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x007ACC50 has its own row.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<CCharString, std::pair<CCharString const, bool >, std::_Select1st<std::pair<CCharString const, bool > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, bool > > >::clear();
