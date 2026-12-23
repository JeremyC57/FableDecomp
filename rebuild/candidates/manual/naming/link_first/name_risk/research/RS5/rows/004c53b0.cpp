// __thiscall std::_Rb_tree<void *, struct std::pair<void *const, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>, struct std::_Select1st<struct std::pair<void *const, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>>, struct std::less<void *>, class std::allocator<struct std::pair<void *const, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>>>::~_Rb_tree<void *, struct std::pair<void *const, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>, struct std::_Select1st<struct std::pair<void *const, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>>, struct std::less<void *>, class std::allocator<struct std::pair<void *const, struct NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>>>(void)
// Leaf: ??1?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C53B0
// Name: calls the landed _M_erase of this tree at 004c4490.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004C4490 + pair order. Was ??1CRetailTree_erase004c4490@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004C4490 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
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

template std::_Rb_tree<void*, std::pair<void* const, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry >, std::_Select1st<std::pair<void* const, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry > >, std::less<void* >, std::allocator<std::pair<void* const, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry > > >::~_Rb_tree();
