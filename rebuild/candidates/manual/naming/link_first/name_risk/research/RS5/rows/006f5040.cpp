// __thiscall std::map<unsigned __int64, struct CCombatantInfo, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, struct CCombatantInfo>>>::~map<unsigned __int64, struct CCombatantInfo, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, struct CCombatantInfo>>>(void)
// Leaf: ??1?$map@_KUCCombatantInfo@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F5040
// Name: calls the landed _M_erase of this tree at 006f4c20.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x006F4C20 + pair order. Was ??1CRetailTree_erase006f4c20@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x006F4C20 has its own row.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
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

template std::map<unsigned __int64, CCombatantInfo, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo > > >::~map();
