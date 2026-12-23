// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x004AA650 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@PAXVCBulletTimeInfo@CBulletTimeManager@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AD1D0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<void*, CBulletTimeManager::CBulletTimeInfo, std::less<void*>, std::allocator<std::pair<void* const,
//   CBulletTimeManager::CBulletTimeInfo> > >, the type of the landed callee 0x004AA650 (_M_erase).
// Name: FableWin.pdb, world.obj. Order: of the two bodies over this callee this is the higher; VC7.1 writes a called function before its caller, and
//   ~map calls ~_Rb_tree (EXTRA_RULES 2026-12-23).
// Was the stand-in ??1CRetailTree_erase004aa650@@QAE@XZ, shared with 0x004AC4E0.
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
