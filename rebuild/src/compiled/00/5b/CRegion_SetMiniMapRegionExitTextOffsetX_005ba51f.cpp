#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// CRegion::SetMiniMapRegionExitTextOffsetX @ 0x005ba51f
// Retail: swaps a pointer-sized member (offset 0) through a cdecl helper,
// writing the OLD value out through the first stack argument.
//   edi = this->m0;
//   this->m0 = helper(edi);
//   *out = edi;
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?RegionExitTextHelper@@YAHH@Z.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"


struct CRegion_MiniMap {
    int m0;  // offset 0x00: pointer/handle that gets swapped
};

// this-in-ecx setter. ret 8 => two dwords of stack args (out + one unused/ignored).
void __fastcall CRegion_SetMiniMapRegionExitTextOffsetX(
        CRegion_MiniMap* self, int /*edx*/, int* out, int /*ignored*/)
{
    int old = self->m0;
    self->m0 = (int)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)old);
    *out = old;
}