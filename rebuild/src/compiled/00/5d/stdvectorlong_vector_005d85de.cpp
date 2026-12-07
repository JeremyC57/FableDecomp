// std::vector<NUISystem::CComponent*>::vector(const vector& x) -- STLport vector copy constructor (POD pointer element): size the base
//   from x, then memmove-copy x's elements and set the finish
// Leaf: ??0?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D85DE, 52 bytes, `ret 4` (thiscall, returns this). Only call site: 0x005CE0C1 inside
//   CTCInventoryStats::CreateExperienceSliders 0x005CDD86, which copies the vector<NUISystem::CComponent*> that Ego_r.pdb + FableWin.pdb
//   ?CreateExperienceSliders@CTCInventoryStats@@QAE?AV?$vector@PAVCComponent@NUISystem@@...@std@@XZ returns; the binder 0x005CDD86
//   already spells this symbol at 0x005D85DE. Catalog label "lua_stackspace" is propagated (no Lua here).
// Callees: _Vector_base<NUISystem::CComponent*>(size_t n, const allocator&) 0x005D82F3 (out of line; that row's self) and STLport
//   ?__copy_trivial@std@@YIPAXPBX0PAX@Z 0x00405BA0 (Ego_r / FableWin; `__fastcall` memmove helper, FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE).
// Body: stlport/fable_containers.h vector(const vector& x) : _Vector_base(x.size(), x.get_allocator())
//   { _M_finish = __uninitialized_copy(x._M_start, x._M_finish, _M_start, is_POD_type()); } (POD: the forwarder to __copy_trivial).
// Shape: frame-pointer size TU; get_allocator()'s empty result is homed in the dead high byte of x's slot (`lea eax,[ebp+0Bh]`),
//   size() is `(finish - start) >> 2`.
// Port (agent DEF34): was a row-local std::vector<long> model whose self ??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z is also
//   0x00514160's (T3 nf345) and whose callee spelling bound _Vector_base<long> at 0x005D82F3 (DEF33 NAME_FIXES). Now the shared
//   stlport/fable_containers.h vector, element from engine/NUISystem_CComponent.h; explicit instantiation of the copy constructor only.
#pragma optimize("y", off)
#pragma optimize("s", on)
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CComponent.h"

template std::vector<NUISystem::CComponent*, std::allocator<NUISystem::CComponent*> >::vector(
    const std::vector<NUISystem::CComponent*, std::allocator<NUISystem::CComponent*> >&);
