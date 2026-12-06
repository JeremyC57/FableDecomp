// std::map<unsigned long, NUISystem::CUIState>::`scalar deleting destructor'(unsigned int flags) -- run the tree destructor, then free the
//   object when bit 0 is set
// Leaf: ??_G?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CB7F, 28 bytes, thiscall, `ret 4`, /Os (optimize("s")).
// Identity: FableWin.pdb ??_G?$map@KVCUIState@NUISystem@@...@std@@QAEPAXI@Z (one PDB: FableWin only), the compiler-generated non-virtual
//   `??_G` of the UI-state map (CComponent::States, NUISystem_CComponent.h): its only callee is 0x0042B755, the out-of-line
//   ~_Rb_tree<unsigned long, pair<const unsigned long, CUIState>, ...> (landed, Leaf = that symbol; reloc_bindings witness 0x0053CD05);
//   map's own destructor is implicit and inline. No retail reference (unreferenced COMDAT, like the landed map ??_G 0x004ADDF0).
// PRIORITY def23 (DEF23, BRIEF_DEF23 scope 3): was the made-up `?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z`
//   (__fastcall thiscall emulation) calling the made-up binder `?AutoTinyScalarDestructor_0042b755@@YIXPAX@Z`; now the shared
//   stlport/fable_map.h tree with its destructor declared only (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY: the call to 0x0042B755).
// Shape: the delete-expression in DeleteUIStateMap forces the `??_G` into the object (not part of the retail body; the landed
//   0x004ADDF0 form).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
void DeleteUIStateMap(std::map<unsigned long, NUISystem::CUIState>* states)   // forces the scalar deleting destructor; not retail
{
    delete states;
}
