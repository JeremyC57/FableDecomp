#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// Byte-exact reconstruction of SetMiniMapRegionExitTextOffsetX @ 0x00578e02
// __fastcall void CRegion::SetMiniMapRegionExitTextOffsetX(CCharString* out, float unused)
// (rewritten as __fastcall; this in ecx)
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?Helper@@YAHPAX@Z.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"

class CCharString { public:
    void* p;
};

// callee at 0x4292c0: takes the old pointer, returns a new pointer.
// value-returning cdecl helper (arg pushed, cleaned by caller pop ecx)

class CRegion { public:
    void* field0;
};

void __fastcall SetMiniMapRegionExitTextOffsetX(CRegion* self, void* /*edx*/, CCharString* out, float unused)
{
    void* old = self->field0;
    self->field0 = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)old);
    out->p = old;
}