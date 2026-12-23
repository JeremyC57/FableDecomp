// __thiscall std::map<class CThingCreatureBase *, struct CTCDivineWrath::PerCreatureInfo, struct std::less<class CThingCreatureBase *>, class std::allocator<struct std::pair<class CThingCreatureBase *const, struct CTCDivineWrath::PerCreatureInfo>>>::~map<class CThingCreatureBase *, struct CTCDivineWrath::PerCreatureInfo, struct std::less<class CThingCreatureBase *>, class std::allocator<struct std::pair<class CThingCreatureBase *const, struct CTCDivineWrath::PerCreatureInfo>>>(void)
// Leaf: ??1?$map@PAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@U?$less@PAVCThingCreatureBase@@@std@@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00792B70
// Name: calls the landed _M_erase of this tree at 00792300.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00792300 + pair order. Was ??1CRetailTree_erase00792300@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00792300 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_map.h"
#include "engine/CTCDivineWrath.h"

template std::map<CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo, std::less<CThingCreatureBase* >, std::allocator<std::pair<CThingCreatureBase* const, CTCDivineWrath::PerCreatureInfo > > >::~map();
