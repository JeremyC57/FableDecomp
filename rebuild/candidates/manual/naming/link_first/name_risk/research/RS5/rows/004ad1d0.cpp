// __thiscall std::map<void *, class CBulletTimeManager::CBulletTimeInfo, struct std::less<void *>, class std::allocator<struct std::pair<void *const, class CBulletTimeManager::CBulletTimeInfo>>>::~map<void *, class CBulletTimeManager::CBulletTimeInfo, struct std::less<void *>, class std::allocator<struct std::pair<void *const, class CBulletTimeManager::CBulletTimeInfo>>>(void)
// Leaf: ??1?$map@PAXVCBulletTimeInfo@CBulletTimeManager@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AD1D0
// Name: calls the landed _M_erase of this tree at 004aa650.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004AA650 + pair order. Was ??1CRetailTree_erase004aa650@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004AA650 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#include "stlport/fable_map.h"
#include "engine/CBulletTimeManager.h"

template std::map<void*, CBulletTimeManager::CBulletTimeInfo, std::less<void* >, std::allocator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > > >::~map();
