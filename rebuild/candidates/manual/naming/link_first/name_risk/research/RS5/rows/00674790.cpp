// void __thiscall std::_Rb_tree<class CCharString, struct std::pair<class CCharString const, long>, struct std::_Select1st<struct std::pair<class CCharString const, long>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, long>>>::clear(void)
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00674790
// Name: calls the landed _M_erase of this tree at 0043020a.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x0043020A + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x0043020A has its own row.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::_Rb_tree<CCharString, std::pair<CCharString const, long >, std::_Select1st<std::pair<CCharString const, long > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, long > > >::clear();
