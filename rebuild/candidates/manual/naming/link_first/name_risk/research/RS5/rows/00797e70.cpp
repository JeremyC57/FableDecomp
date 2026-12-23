// __thiscall std::map<class CThingCreatureBase *, struct CTCUnholyPower::PerCreatureInfo, struct std::less<class CThingCreatureBase *>, class std::allocator<struct std::pair<class CThingCreatureBase *const, struct CTCUnholyPower::PerCreatureInfo>>>::~map<class CThingCreatureBase *, struct CTCUnholyPower::PerCreatureInfo, struct std::less<class CThingCreatureBase *>, class std::allocator<struct std::pair<class CThingCreatureBase *const, struct CTCUnholyPower::PerCreatureInfo>>>(void)
// Leaf: ??1?$map@PAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@U?$less@PAVCThingCreatureBase@@@std@@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00797E70
// Name: calls the landed _M_erase of this tree at 00797840.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00797840 + pair order. Was ??1CRetailTree_erase00797840@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00797840 has its own row.
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ADDANDCOPYTC
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#include "stlport/fable_map.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCUnholyPower.h"

template std::map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo, std::less<CThingCreatureBase* >, std::allocator<std::pair<CThingCreatureBase* const, CTCUnholyPower::PerCreatureInfo > > >::~map();
