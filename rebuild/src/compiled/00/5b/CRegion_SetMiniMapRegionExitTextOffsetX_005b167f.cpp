// std::_Rb_tree_iterator<std::pair<NUISystem::CComponent* const, std::pair<long, long> >, std::_Nonconst_traits<std::pair<NUISystem::CComponent* const, std::pair<long, long> > > >::operator++() -- STLport 4.6
// The iterator of map<NUISystem::CComponent*, std::pair<long, long> > in the object of CTCInventoryTrade: the node goes one step on through std::_Rb_global<bool>::_M_increment (0x004292C0).
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B167F, 17 bytes, compiled for size. Nothing in Fable.exe refers to it.
// Name: the operator is proven by the code. The element type comes from the place in the object, compared with a compiled model in the source order of FableWin.pdb; it may be
//   exchanged within the four types of the file. No PDB has the name: all three were built with another standard library.
//   It stands before 0x005B1690, a constructor that copies 4 and 8 bytes, as pair<CComponent* const, pair<long, long> > has it; all four source orders tried put it there.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment only declared, as in the other rows of this file
#include "stlport/fable_map.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace NUISystem { class CComponent; }

template std::_Rb_tree_iterator<std::pair<NUISystem::CComponent* const, std::pair<long, long> >, std::_Nonconst_traits<std::pair<NUISystem::CComponent* const, std::pair<long, long> > > >&
    std::_Rb_tree_iterator<std::pair<NUISystem::CComponent* const, std::pair<long, long> >, std::_Nonconst_traits<std::pair<NUISystem::CComponent* const, std::pair<long, long> > > >::operator++();
