// std::_Vector_base<NUISystem::CComponent*>::_Vector_base(size_t n, const allocator_type& a) -- STLport vector base sized constructor:
//   null the three pointers, malloc n elements (none for zero), finish = start, end of storage = start + n
// Leaf: ??0?$_Vector_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@IABV?$allocator@PAVCComponent@NUISystem@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D82F3, 52 bytes (unaligned entry, size TU), thiscall, `ret 8` (n and the
//   allocator reference; returns this).
// Identity: element NUISystem::CComponent* (4 bytes: `shl eax,2` / `lea [eax+edi*4]`): its only caller is the vector copy constructor
//   0x005D85DE, whose only caller 0x005CE0C1 copies the vector<NUISystem::CComponent*> returned by CTCInventoryStats::
//   CreateExperienceSliders (Ego_r.pdb + FableWin.pdb). Family G010 (10 bodies, 4- and 8-byte elements, each its own COMDAT: retail
//   has no ICF, so each address is one element type); the manifest label "LuaStack_Initialize" is propagated/behavioural.
// Callees: malloc 0x00BFEA0E (`__cdecl`, `pop ecx`) through the inline allocator::allocate (`n ? malloc(n * size) : 0`; the
//   zero register doubles as the null result).
// Body: stlport/fable_containers.h _Vector_base(size_t n, const _Alloc& a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
//   { _M_start = _M_end_of_storage.allocate(n); _M_finish = _M_start; _M_end_of_storage._M_data = _M_start + n; }
// Port (agent DEF34): was a row-local std model (allocator / _STLP_alloc_proxy / _Vector_base); now the shared
//   stlport/fable_containers.h, element from engine/NUISystem_CComponent.h; explicit instantiation of this constructor only.
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CComponent.h"

template std::_Vector_base<NUISystem::CComponent*, std::allocator<NUISystem::CComponent*> >::_Vector_base(
    size_t, const std::allocator<NUISystem::CComponent*>&);
