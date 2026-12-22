// std map<void*, CBulletTimeManager::CBulletTimeInfo> tree -- STLport 4.6 _tree.c insert_unique(iterator, const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@PAXU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Select1st@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Nonconst_traits@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@2@U32@ABU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C6BC0.
// Identity: its own landed spelling. STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#include "stlport/fable_map.h"
#include "engine/CBulletTimeManager.h"
template std::_Rb_tree_iterator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo >, std::_Nonconst_traits<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > > > std::_Rb_tree<void*, std::pair<void* const, CBulletTimeManager::CBulletTimeInfo >, std::_Select1st<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > >, std::less<void* >, std::allocator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > > >::insert_unique(std::_Rb_tree_iterator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo >, std::_Nonconst_traits<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > > >, const std::pair<void* const, CBulletTimeManager::CBulletTimeInfo >&);
