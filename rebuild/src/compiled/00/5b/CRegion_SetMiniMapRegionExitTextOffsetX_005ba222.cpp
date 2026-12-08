#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// CRegion::SetMiniMapRegionExitTextOffsetX @ 005ba222
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _helper_4292c0.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"
class CRegion { public:
    void* f0;
};


CRegion* __fastcall SetMiniMapRegionExitTextOffsetX(CRegion* self)
{
    self->f0 = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)self->f0);
    return self;
}