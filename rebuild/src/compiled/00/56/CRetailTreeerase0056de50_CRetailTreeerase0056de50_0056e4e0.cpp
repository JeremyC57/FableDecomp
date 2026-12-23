// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x0056DE50 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@JV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056E4E0, 66 bytes; called by CTCBoastUI's function 0x0056AD40.
// Type: std::map<long, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry*> >, std::less<long>, std::allocator<std::pair<long
//   const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry*> > > > >, the type of the callee 0x0056DE50 (_M_erase).
// Name: FableWin.pdb, tc_boast_ui.obj. Order: this body directly follows the container's constructor 0x0056E4A0; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase0056de50@@QAE@XZ, shared with 0x0056E450.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<long, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > >, std::less<long >, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > > >::~map();
