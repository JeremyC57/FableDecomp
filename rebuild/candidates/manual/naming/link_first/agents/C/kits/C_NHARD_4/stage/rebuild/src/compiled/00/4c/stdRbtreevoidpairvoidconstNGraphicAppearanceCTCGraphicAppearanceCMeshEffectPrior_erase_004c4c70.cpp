// std::map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> tree -- STLport 4.6 _tree.h erase(iterator): unlink and rebalance, release the entry's counted mesh effect, free the node, decrement the count
// Leaf: ?erase@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C4C70, 78 bytes, `ret 4` (the iterator by value).
// Identity: the caller is NGraphicAppearance::CTCGraphicAppearance::ClearMeshEffect 0x004BFE20 on MeshEffects +0x0C, a map<void*, CMeshEffectPriorityEntry>
//   in Ego_r.pdb. STLport spelling, in no PDB name set (the PDB builds use another STL).
// Callees: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, free 0x00BFEA14; the mesh effect's virtual slot 1 (+4) when its last reference goes.
// Shape: _Destroy of the value runs ~CIVCountedPointer<CEngineMeshEffect> (`if (p) { release; p = 0; }`); deallocate is a null-tested free.
// Model: the shared stlport/fable_map.h, engine/CIVCountedPointer.h and engine/NGraphicAppearance_CTCGraphicAppearance.h; the explicit instantiation emits the member as its own COMDAT.
#include "fable_compiler.h"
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
