// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00797840 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@PAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@U?$less@PAVCThingCreatureBase@@@std@@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00797E70, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo, std::less<CThingCreatureBase*>, std::allocator<std::pair<CThingCreatureBase*
//   const, CTCUnholyPower::PerCreatureInfo> > >, the type of the landed callee 0x00797840 (_M_erase).
// Name: FableWin.pdb, tc_unholy_power.obj. Order: this body directly follows the container's constructor 0x00797E30; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00797840@@QAE@XZ, shared with 0x00797C20.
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
