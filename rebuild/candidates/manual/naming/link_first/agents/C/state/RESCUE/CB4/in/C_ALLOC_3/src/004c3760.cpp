// std::map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> tree -- STLport 4.6 _tree.h find(const key&), the member template
// Leaf: ??$find@PAX@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@1@ABQAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3760, 71 bytes, `ret 8`. Called at 0x004BFE3C in CTCGraphicAppearance::ClearMeshEffect 0x004BFE20 with its member
//   MeshEffects (Ego_r.pdb), and at 0x004C3DFB in the find of the map itself 0x004C3DF0 (not landed, unreferenced).
// Model: as 0x004C4C70 and 0x004C5040.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PUBLIC
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
typedef std::pair<void* const, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> TValue;
typedef std::_Rb_tree<void*, TValue, std::_Select1st<TValue>, std::less<void*>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::find<void*>(void* const&);
