// Leaf: ?AdvanceIteratorReturnOld_0057f564@@YIXPAVCRegion@@HPAHH@Z
// Name: AdvanceIteratorReturnOld_0057f564 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (AdvanceIteratorReturnOld) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
// Class: engine/CRegion.h, for the name of the parameter only. What stands there is an iterator of a tree, whose only member is the node.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#include "stlport/fable_map.h"
#include "engine/CRegion.h"
#pragma optimize("s", on)
void __fastcall AdvanceIteratorReturnOld_0057f564(CRegion* self, int edx_dummy, int* out, int unused)
{
    std::_Rb_tree_node_base*& node = *(std::_Rb_tree_node_base**)self;       // the iterator's only member
    std::_Rb_tree_node_base* old = node;
    node = std::_Rb_global<bool>::_M_increment(old);
    *(std::_Rb_tree_node_base**)out = old;
}
