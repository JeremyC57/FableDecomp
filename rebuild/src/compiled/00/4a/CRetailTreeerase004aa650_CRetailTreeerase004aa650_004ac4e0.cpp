// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x004AA650 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@PAXU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Select1st@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AC4E0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<void*, std::pair<void* const, CBulletTimeManager::CBulletTimeInfo>, std::_Select1st<std::pair<void* const,
//   CBulletTimeManager::CBulletTimeInfo> >, std::less<void*>, std::allocator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo> > >, the
//   type of the landed callee 0x004AA650 (_M_erase).
// Order: of the two bodies over this callee this is the lower, the other is 0x004AD1D0; VC7.1 writes a called function before its caller, and the
//   container's destructor calls ~_Rb_tree (EXTRA_RULES 2026-12-23). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase004aa650@@QAE@XZ, shared with 0x004AD1D0.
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
