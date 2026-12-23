// __thiscall std::_Rb_tree<class CCharString, struct std::pair<class CCharString const, struct std::pair<long, long>>, struct std::_Select1st<struct std::pair<class CCharString const, struct std::pair<long, long>>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, struct std::pair<long, long>>>>::~_Rb_tree<class CCharString, struct std::pair<class CCharString const, struct std::pair<long, long>>, struct std::_Select1st<struct std::pair<class CCharString const, struct std::pair<long, long>>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, struct std::pair<long, long>>>>(void)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00756720
// Name: calls the landed _M_erase of this tree at 00755e80.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00755E80 + pair order. Was ??1CRetailTree_erase00755e80@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00755E80 has its own row.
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

template std::_Rb_tree<CCharString, std::pair<CCharString const, std::pair<long, long > >, std::_Select1st<std::pair<CCharString const, std::pair<long, long > > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, std::pair<long, long > > > >::~_Rb_tree();
