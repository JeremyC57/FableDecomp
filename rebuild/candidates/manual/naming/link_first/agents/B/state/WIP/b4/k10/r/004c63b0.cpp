// std map<void*, CBulletTimeManager::CBulletTimeInfo> tree -- STLport 4.6 _tree.h iterator pre-increment (_Rb_global::_M_increment expanded)
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Nonconst_traits@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C63B0, 62 bytes.
// Identity: the landed row 0x004C6BC0 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#include "stlport/fable_map.h"
#include "engine/CBulletTimeManager.h"
template std::_Rb_tree_iterator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo >, std::_Nonconst_traits<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > > >& std::_Rb_tree_iterator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo >, std::_Nonconst_traits<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo > > >::operator++();
