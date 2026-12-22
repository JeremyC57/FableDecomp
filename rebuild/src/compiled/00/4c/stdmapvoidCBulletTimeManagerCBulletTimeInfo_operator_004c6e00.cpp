// std map<void*, CBulletTimeManager::CBulletTimeInfo> tree -- STLport 4.6 _map.h operator[]
// Leaf: ??A?$map@PAXVCBulletTimeInfo@CBulletTimeManager@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@4@@std@@QAEAAVCBulletTimeInfo@CBulletTimeManager@@ABQAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C6E00.
// Identity: the landed row 0x004C6170 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_CBULLETTIMEINFO_CTOR
#include "stlport/fable_map.h"
#include "engine/CBulletTimeManager.h"
template CBulletTimeManager::CBulletTimeInfo& std::map<void*, CBulletTimeManager::CBulletTimeInfo >::operator[](void* const&);
