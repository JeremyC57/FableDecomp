#pragma optimize("s",on)
// Leaf: ?AdvanceIteratorReturnOld_0042a0ce@@YIXPAVCRegion@@HPAHH@Z
// Name: AdvanceIteratorReturnOld_0042a0ce is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (AdvanceIteratorReturnOld) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _RegionExitTextHelper.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"
class CRegion { public: int field0; };
void __fastcall AdvanceIteratorReturnOld_0042a0ce(CRegion* self, int edx_dummy, int* out, int unused)
{
    int old = self->field0;
    self->field0 = (int)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)old);
    *out = old;
}