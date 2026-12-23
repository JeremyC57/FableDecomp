// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x004C4490 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@PAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C5840, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry, std::less<void*>, std::allocator<std::pair<void* const,
//   NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> > >, the type of the landed callee 0x004C4490 (_M_erase).
// Name: FableWin.pdb, tc_graphic_appearance.obj. Order: this body directly follows the container's constructor 0x004C5800; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase004c4490@@QAE@XZ, shared with 0x004C53B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PUBLIC
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "stlport/fable_map.h"

template std::map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry, std::less<void* >, std::allocator<std::pair<void* const, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry > > >::~map();
