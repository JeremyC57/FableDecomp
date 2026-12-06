// std::_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, ...>::clear() -- STLport 4.6: when the tree is non-empty,
//   _M_erase(_M_root()) (0x0042A1B6), then reset the header (leftmost = header, root = 0, rightmost = header) and the node count.
// Leaf: ?clear@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042ABE1, 41 bytes (size TU).
// Name fix (agent DEF21, 2026-12-06; landing def20_cp recipe, the /Os map<unsigned long, CUIState> owner family of 0x0042A1B6): retail ~_Rb_tree 0x0042B755 (call at
//   0x0042B758), CManager::Action 0x0041E6D3 (0x00420EC3) and _Rb_tree::operator= 0x0042CE7A (0x0042CE86) call it; the landed 0x0042CE7A
//   already binds this STLport spelling here (reloc_bindings), the second source with this body (it erases through 0x0042A1B6).
//   The junk stand-in spelling is replaced by stlport/fable_map.h + the shared engine/NUISystem_CUIState.h, explicit instantiation
//   (precedent NF202, 0x00579D97). STL instance names are in no PDB name set: descriptive-by-library (the repo STLport header spelling).
#pragma optimize("s", on)
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_map.h"
namespace std {
template void _Rb_tree<unsigned long, pair<unsigned long const, NUISystem::CUIState>, _Select1st<pair<unsigned long const, NUISystem::CUIState> >, less<unsigned long>, allocator<pair<unsigned long const, NUISystem::CUIState> > >::clear();
}
