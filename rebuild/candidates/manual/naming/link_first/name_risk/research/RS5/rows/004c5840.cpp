// __thiscall std::map<void *, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry, struct std::less<void *>, class std::allocator<struct std::pair<void *const, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>>>::~map<void *, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry, struct std::less<void *>, class std::allocator<struct std::pair<void *const, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>>>(void)
// Leaf: ??1?$map@PAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C5840
// Name: calls the landed _M_erase of this tree at 004c4490.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004C4490 + pair order. Was ??1CRetailTree_erase004c4490@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004C4490 has its own row.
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
