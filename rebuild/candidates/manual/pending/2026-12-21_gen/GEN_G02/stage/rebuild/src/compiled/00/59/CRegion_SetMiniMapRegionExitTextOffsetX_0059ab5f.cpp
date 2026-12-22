#pragma optimize("s",on)
// Leaf: ?TreeIteratorIncrement_0059ab5f@T@@QAEPAU1@XZ
// Name: TreeIteratorIncrement_0059ab5f is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (TreeIteratorIncrement) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Rb_tree_iterator::operator++; later evidence replaces it.
//   Body of _Rb_tree_iterator<T>::operator++() (STLport _tree.h): f0 = _M_increment(f0); return *this. No call, jump or stored pointer to it was found in the exe.
//   Best lead (weak, from neighbours only): iterator increment of map<FRONTEND_SCREEN, NUISystem::CComponent*>; the tree helpers at 0x0059AF2A,
//   0x0059AF83 and 0x0059B098 have that item type. Not proven: item type (CFrontEndManager also has map<CWideString,bool> Signatures) and
//   const or non-const.
//   The class token T is a stand-in; the landed CRegion was a propagated label.
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c), called through stlport/fable_map.h.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"

struct T {
    std::_Rb_tree_node_base* f0;
    T* TreeIteratorIncrement_0059ab5f();
};
T* T::TreeIteratorIncrement_0059ab5f()
{
    f0 = std::_Rb_global<bool>::_M_increment(f0);
    return this;
}
