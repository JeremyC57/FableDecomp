// std::_Rb_tree_iterator<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> >, std::_Nonconst_traits<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> > > >::operator++() -- STLport 4.6
// The iterator of map<NUISystem::CComponent*, std::pair<CWideString, long> > in the object of CTCInventoryTrade: the node goes one step on through std::_Rb_global<bool>::_M_increment (0x004292C0).
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B16E8, 17 bytes, compiled for size. Nothing in Fable.exe refers to it.
// Name: the operator is proven by the code. The element type comes from the place in the object, compared with a compiled model in the source order of FableWin.pdb; it may be
//   exchanged within the four types of the file. No PDB has the name: all three were built with another standard library.
//   It stands before operator++ of the const iterator of map<long, long> 0x005B16FF, as in the model with the source order of FableWin.pdb; other orders give another place.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment only declared, as in the other rows of this file
#include "stlport/fable_map.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace NUISystem { class CComponent; }
class CWideString;
template std::_Rb_tree_iterator<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> >, std::_Nonconst_traits<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> > > >&
    std::_Rb_tree_iterator<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> >, std::_Nonconst_traits<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> > > >::operator++();
