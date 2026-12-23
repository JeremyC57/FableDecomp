// __thiscall std::_Rb_tree<void *, struct std::pair<void *const, class CBulletTimeManager::CBulletTimeInfo>, struct std::_Select1st<struct std::pair<void *const, class CBulletTimeManager::CBulletTimeInfo>>, struct std::less<void *>, class std::allocator<struct std::pair<void *const, class CBulletTimeManager::CBulletTimeInfo>>>::~_Rb_tree<void *, struct std::pair<void *const, class CBulletTimeManager::CBulletTimeInfo>, struct std::_Select1st<struct std::pair<void *const, class CBulletTimeManager::CBulletTimeInfo>>, struct std::less<void *>, class std::allocator<struct std::pair<void *const, class CBulletTimeManager::CBulletTimeInfo>>>(void)
// Leaf: ??1?$_Rb_tree@PAXU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Select1st@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AC4E0
// Name: calls the landed _M_erase of this tree at 004aa650.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004AA650 + pair order. Was ??1CRetailTree_erase004aa650@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004AA650 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#include "stlport/fable_map.h"
#include "engine/CBulletTimeManager.h"

template std::_Rb_tree<void*, std::pair<void* const, CBulletTimeManager::CBulletTimeInfo >, std::_Select1st<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > >, std::less<void* >, std::allocator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > > >::~_Rb_tree();
