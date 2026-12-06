// std::_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, ...>::~_Rb_tree() -- STLport 4.6: clear() (0x0042ABE1),
//   then free the header node (_M_header._M_data; free 0x00BFEA14).
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042B755, 23 bytes (size TU).
// Name fix (agent DEF21, 2026-12-06; landing def20_cp recipe, the /Os map<unsigned long, CUIState> owner family of 0x0042A1B6): the landed 0x0053CD05
//   (vector<map<unsigned long, CUIState> >::erase) binds this STLport spelling here (reloc_bindings), and the body calls 0x0042ABE1 (the
//   CUIState tree clear) before freeing the header node.
//   The junk stand-in spelling is replaced by stlport/fable_map.h + the shared engine/NUISystem_CUIState.h, explicit instantiation
//   (precedent NF202, 0x00579D97). STL instance names are in no PDB name set: descriptive-by-library (the repo STLport header spelling).
#pragma optimize("s", on)
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<unsigned long, pair<unsigned long const, NUISystem::CUIState>, _Select1st<pair<unsigned long const, NUISystem::CUIState> >, less<unsigned long>, allocator<pair<unsigned long const, NUISystem::CUIState> > >::~_Rb_tree();
}
