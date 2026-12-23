// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x006F4C20 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@_KUCCombatantInfo@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F5040, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<unsigned __int64, CCombatantInfo, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo> > >,
//   the type of the landed callee 0x006F4C20 (_M_erase).
// Name: FableWin.pdb, combat_manager.obj. Order: this body directly follows the container's constructor 0x006F5000; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase006f4c20@@QAE@XZ, shared with 0x006F4DF0.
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
