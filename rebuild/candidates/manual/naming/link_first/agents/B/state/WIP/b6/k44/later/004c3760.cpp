// std::_Rb_tree of map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>::find<void*>(void* const&) -- STLport 4.6 _tree.h
// Leaf: ??$find@PAX@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@1@ABQAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3760, 71 bytes, `ret 8` (hidden iterator result and the key by reference).
// Identity: CTCGraphicAppearance::MeshEffects (+0x0C), called by ClearMeshEffect 0x004BFE20. Ego_r.pdb has the member with this type, FableWin.pdb the
//   (Dinkumware) find of this map, non-const only; the caller hands the found node to the map's erase 0x004C4C70, which releases a counted pointer at +0x14.
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
struct CTCGraphicAppearanceMeshEffects : NGraphicAppearance::CTCGraphicAppearance {
    typedef CMeshEffectPriorityEntry TEntry;
};
typedef std::pair<void* const, CTCGraphicAppearanceMeshEffects::TEntry> CMeshEffectValue;
typedef std::_Rb_tree<void*, CMeshEffectValue, std::_Select1st<CMeshEffectValue>, std::less<void*>, std::allocator<CMeshEffectValue> > CMeshEffectTree;
template CMeshEffectTree::iterator CMeshEffectTree::find<void*>(void* const&);
