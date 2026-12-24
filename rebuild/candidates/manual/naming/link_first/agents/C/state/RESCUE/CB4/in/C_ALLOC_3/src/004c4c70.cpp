// std::map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> tree -- STLport 4.6 _tree.h erase(iterator): unlink and rebalance (_Rb_global<bool>::_Rebalance_for_erase 0x0042A34E), destroy the
//   value (the entry's counted mesh effect is released), free the node (0x00BFEA14), decrement the count
// Leaf: ?erase@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C4C70, 78 bytes, `ret 4`. The only caller is CTCGraphicAppearance::ClearMeshEffect 0x004BFE20 (member MeshEffects, Ego_r.pdb).
// Model: the shared stlport/fable_map.h and the shared header of the element type; the explicit instantiation emits the member.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PUBLIC
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
typedef std::pair<void* const, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> TValue;
typedef std::_Rb_tree<void*, TValue, std::_Select1st<TValue>, std::less<void*>, std::allocator<TValue> > TTree;
template void TTree::erase(TTree::iterator);
