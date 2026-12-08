#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// CRegion::SetMiniMapRegionExitTextOffsetX @ 005b1890
// Body per retail disasm: swaps a pointer-sized member through a cdecl helper.
//   edi = self->m0; self->m0 = helper(edi); *out = edi;
// The float param is present in the ABI (ret 8) but unused by the body.
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _SetMiniMapRegionExitTextOffsetX_helper.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"


class CRegion { public:
    int m0;
};

class CCharString { public:
    int h0;
};

void __fastcall CRegion_SetMiniMapRegionExitTextOffsetX(CRegion* self, int edx, CCharString* out, float x)
{
    (void)edx;
    (void)x;
    int old = self->m0;
    self->m0 = (int)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)old);
    out->h0 = old;
}