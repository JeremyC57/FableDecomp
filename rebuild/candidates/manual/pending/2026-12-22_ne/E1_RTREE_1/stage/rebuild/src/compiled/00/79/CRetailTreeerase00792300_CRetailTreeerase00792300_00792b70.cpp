// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00792300 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@PAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@U?$less@PAVCThingCreatureBase@@@std@@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCDivineWrath@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00792B70, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo, std::less<CThingCreatureBase*>, std::allocator<std::pair<CThingCreatureBase*
//   const, CTCDivineWrath::PerCreatureInfo> > >, the type of the landed callee 0x00792300 (_M_erase).
// Name: FableWin.pdb, tc_divine_wrath.obj. Order: this body directly follows the container's constructor 0x00792B30; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00792300@@QAE@XZ, shared with 0x00792880.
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
