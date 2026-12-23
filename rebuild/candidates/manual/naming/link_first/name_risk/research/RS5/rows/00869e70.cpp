// __thiscall std::_Rb_tree<class CDefPointer<class CArmourDef const>, struct std::pair<class CDefPointer<class CArmourDef const> const, float>, struct std::_Select1st<struct std::pair<class CDefPointer<class CArmourDef const> const, float>>, class CCompareDefPointer<class CArmourDef const, float>, class std::allocator<struct std::pair<class CDefPointer<class CArmourDef const> const, float>>>::~_Rb_tree<class CDefPointer<class CArmourDef const>, struct std::pair<class CDefPointer<class CArmourDef const> const, float>, struct std::_Select1st<struct std::pair<class CDefPointer<class CArmourDef const> const, float>>, class CCompareDefPointer<class CArmourDef const, float>, class std::allocator<struct std::pair<class CDefPointer<class CArmourDef const> const, float>>>(void)
// Leaf: ??1?$_Rb_tree@V?$CDefPointer@$$CBVCArmourDef@@@@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@U?$_Select1st@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@3@V?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00869E70
// Name: calls the landed _M_erase of this tree at 00869bb0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00869BB0 + pair order. Was ??1CRetailTree_erase00869bb0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00869BB0 has its own row.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/CCompareDefPointer.h"
#include "engine/CArmourDef.h"

template std::_Rb_tree<CDefPointer<CArmourDef const >, std::pair<CDefPointer<CArmourDef const > const, float >, std::_Select1st<std::pair<CDefPointer<CArmourDef const > const, float > >, CCompareDefPointer<CArmourDef const, float >, std::allocator<std::pair<CDefPointer<CArmourDef const > const, float > > >::~_Rb_tree();
