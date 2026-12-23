// __thiscall std::map<long, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>>>>::~map<long, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>>>>(void)
// Leaf: ??1?$map@JV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056E4E0
// Name: the landed map<long,vector<CMenuEntry*>> constructor 0056e4a0 lies between its rows.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x0056DE50 + pair order. Was ??1CRetailTree_erase0056de50@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x0056DE50 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<long, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > >, std::less<long >, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > > >::~map();
