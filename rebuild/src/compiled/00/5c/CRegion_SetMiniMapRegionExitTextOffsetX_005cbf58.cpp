#pragma optimize("s",on)
// Leaf: SetMiniMapRegionExitTextOffsetX
// CRegion::SetMiniMapRegionExitTextOffsetX  @ 0x005cbf58
// __fastcall void(CRegion*, CCharString*, float)
//
// push esi; mov esi,ecx; push edi; mov edi,[esi]; push edi; call 0x4292c0
// mov [esi],eax; mov eax,[esp+0x10]; pop ecx; mov [eax],edi; ...; ret 8
//
// Pattern: swap self->m0 with the value produced by the __cdecl helper
// (which takes the old self->m0), and hand the OLD self->m0 back through
// the first out-parameter. The float argument is unused.
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?Region_ExitTextOffsetX_Alloc@@YAPAXPAX@Z.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"

// __cdecl helper at 0x4292c0: takes one pointer, returns a pointer.

class CCharString
{ public:
	void* p;
};

class CRegion
{ public:
	void* m0;

	void SetMiniMapRegionExitTextOffsetX(CCharString* out, float unused);
};

void CRegion::SetMiniMapRegionExitTextOffsetX(CCharString* out, float unused)
{
	void* old = this->m0;
	this->m0 = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)old);
	out->p = old;
	(void)unused;
}