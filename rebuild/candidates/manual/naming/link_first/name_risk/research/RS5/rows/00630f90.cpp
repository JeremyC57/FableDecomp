// __thiscall std::map<enum NUISystem::ETableSprites, long, struct std::less<enum NUISystem::ETableSprites>, class std::allocator<struct std::pair<enum NUISystem::ETableSprites const, long>>>::~map<enum NUISystem::ETableSprites, long, struct std::less<enum NUISystem::ETableSprites>, class std::allocator<struct std::pair<enum NUISystem::ETableSprites const, long>>>(void)
// Leaf: ??1?$map@W4ETableSprites@NUISystem@@JU?$less@W4ETableSprites@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00630F90
// Name: calls the landed _M_erase of this tree at 00630a10.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00630A10 + pair order. Was ??1CRetailTree_erase00630a10@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00630A10 has its own row.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIDef.h"

template std::map<NUISystem::ETableSprites, long, std::less<NUISystem::ETableSprites >, std::allocator<std::pair<NUISystem::ETableSprites const, long > > >::~map();
