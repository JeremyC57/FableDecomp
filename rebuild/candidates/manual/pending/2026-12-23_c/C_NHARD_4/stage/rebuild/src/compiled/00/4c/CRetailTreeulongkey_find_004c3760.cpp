// std::map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> tree -- STLport 4.6 _tree.h template find<void*>(void* const&): the lower-bound walk, then end() unless the found key is not greater; the iterator is returned through the hidden pointer
// Leaf: ??$find@PAX@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@1@ABQAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3760, 71 bytes, `ret 8` (hidden result, key reference).
// Identity: NGraphicAppearance::CTCGraphicAppearance::ClearMeshEffect 0x004BFE20 calls it (at 0x004BFE3C) on the member MeshEffects +0x0C, a
//   map<void*, CMeshEffectPriorityEntry> in Ego_r.pdb. The only other call, at 0x004C3DFB, stands in 0x004C3DF0, which passes its arguments on. STLport spelling (_STLP_MEMBER_TEMPLATES), in no PDB name set (the PDB builds use another STL).
// Shape: _M_find inlined; end() is the header node.
// Model: the shared stlport/fable_map.h and engine/NGraphicAppearance_CTCGraphicAppearance.h; the explicit instantiation emits the member as its own COMDAT.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PUBLIC
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
typedef std::pair<void* const, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> TValue;
typedef std::_Rb_tree<void*, TValue, std::_Select1st<TValue>, std::less<void*>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::find<void*>(void* const&);
