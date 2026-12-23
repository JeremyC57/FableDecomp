// __thiscall std::_Rb_tree<enum NUISystem::ETableSprites, struct std::pair<enum NUISystem::ETableSprites const, long>, struct std::_Select1st<struct std::pair<enum NUISystem::ETableSprites const, long>>, struct std::less<enum NUISystem::ETableSprites>, class std::allocator<struct std::pair<enum NUISystem::ETableSprites const, long>>>::~_Rb_tree<enum NUISystem::ETableSprites, struct std::pair<enum NUISystem::ETableSprites const, long>, struct std::_Select1st<struct std::pair<enum NUISystem::ETableSprites const, long>>, struct std::less<enum NUISystem::ETableSprites>, class std::allocator<struct std::pair<enum NUISystem::ETableSprites const, long>>>(void)
// Leaf: ??1?$_Rb_tree@W4ETableSprites@NUISystem@@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@U?$_Select1st@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@U?$less@W4ETableSprites@NUISystem@@@4@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00630D00
// Name: calls the landed _M_erase of this tree at 00630a10.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00630A10 + pair order. Was ??1CRetailTree_erase00630a10@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00630A10 has its own row.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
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

template std::_Rb_tree<NUISystem::ETableSprites, std::pair<NUISystem::ETableSprites const, long >, std::_Select1st<std::pair<NUISystem::ETableSprites const, long > >, std::less<NUISystem::ETableSprites >, std::allocator<std::pair<NUISystem::ETableSprites const, long > > >::~_Rb_tree();
