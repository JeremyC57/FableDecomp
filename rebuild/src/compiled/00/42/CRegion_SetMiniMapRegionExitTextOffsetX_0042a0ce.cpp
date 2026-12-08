#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _RegionExitTextHelper.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"
class CRegion { public: int field0; };
void __fastcall CRegion_SetMiniMapRegionExitTextOffsetX(CRegion* self, int edx_dummy, int* out, int unused)
{
    int old = self->field0;
    self->field0 = (int)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)old);
    *out = old;
}