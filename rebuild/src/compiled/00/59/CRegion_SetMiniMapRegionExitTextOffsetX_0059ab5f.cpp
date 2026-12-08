#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// Retail 0x0059ab5f CRegion::SetMiniMapRegionExitTextOffsetX
// Body: this->f0 = helper(this->f0); return this;
// helper @0x4292c0 is a cdecl free function taking one arg (pop ecx cleanup).
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?RegionHelper_4292c0@@YAHH@Z.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"


class CRegion
{ public:
    int f0;
    CRegion* SetMiniMapRegionExitTextOffsetX();
};

CRegion* CRegion::SetMiniMapRegionExitTextOffsetX()
{
    this->f0 = (int)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)this->f0);
    return this;
}