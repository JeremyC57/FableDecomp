// Leaf: ?AdvanceIteratorReturnOld_005ba723@@YIXPAVCRegion@@HPAHH@Z
// Name: AdvanceIteratorReturnOld_005ba723 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (AdvanceIteratorReturnOld) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
#define FABLE_RETAIL_STLP_TREE_NODES_ONLY_PASS32
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "stlport/fable_map.h"
#pragma optimize("s", on)
class CRegion { public: int field0; };
void __fastcall AdvanceIteratorReturnOld_005ba723(CRegion* self, int edx_dummy, int* out, int unused)
{
    int old = self->field0;
    self->field0 = (int)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)old);
    *out = old;
}
