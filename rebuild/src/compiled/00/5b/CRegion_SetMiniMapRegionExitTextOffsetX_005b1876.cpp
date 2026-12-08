#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// Retail 0x005b1876 CRegion::SetMiniMapRegionExitTextOffsetX
// Despite the manifest name, the body swaps this->p through a cdecl transform,
// returning the old pointer via an out-param. arg1 (CCharString*) is unused.
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _RegionXformPtr.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"


class CRegion
{ public:
    void *p;
};

void __fastcall CRegion_SetMiniMapRegionExitTextOffsetX(
    CRegion *self, int /*edx*/, void **out, void * /*unused*/)
{
    void *old = self->p;
    self->p = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)old);
    *out = old;
}