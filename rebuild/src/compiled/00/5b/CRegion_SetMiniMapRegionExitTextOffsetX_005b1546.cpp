#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _FableRegionXform_5b1546.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"
#include "rebuild_abi.h"
// CRegion::SetMiniMapRegionExitTextOffsetX @ 0x005b1546
// push esi; mov esi,ecx; push [esi]; call helper; mov [esi],eax; pop ecx; mov eax,esi; pop esi; ret
// Replace this->f0 via a __cdecl transform helper, then return this.
class CRegion;
struct CRegionSub { void *f0; };
class CRegion { public: void *f0; CRegion *SetMiniMapRegionExitTextOffsetX(); };
CRegion *CRegion::SetMiniMapRegionExitTextOffsetX()
{
    f0 = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)f0);
    return this;
}