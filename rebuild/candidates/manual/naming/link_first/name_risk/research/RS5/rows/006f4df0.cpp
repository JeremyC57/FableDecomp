// __thiscall std::_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const, struct CCombatantInfo>, struct std::_Select1st<struct std::pair<unsigned __int64 const, struct CCombatantInfo>>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, struct CCombatantInfo>>>::~_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const, struct CCombatantInfo>, struct std::_Select1st<struct std::pair<unsigned __int64 const, struct CCombatantInfo>>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, struct CCombatantInfo>>>(void)
// Leaf: ??1?$_Rb_tree@_KU?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Select1st@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F4DF0
// Name: calls the landed _M_erase of this tree at 006f4c20.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x006F4C20 + pair order. Was ??1CRetailTree_erase006f4c20@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x006F4C20 has its own row.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/CCombatantInfo.h"

template std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo >, std::_Select1st<std::pair<unsigned __int64 const, CCombatantInfo > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo > > >::~_Rb_tree();
