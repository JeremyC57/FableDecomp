// std::_Deque_base::_Deque_base(const allocator<NUISystem::CComponent*>& __a, size_t __num_elements) -- (<NUISystem::CComponent*>) empty iterators and map, then size the map for n elements
// Leaf: ??0?$_Deque_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCComponent@NUISystem@@@1@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059AEF9, 49 bytes, thiscall, `ret 8`.
// Identity (proven): it calls the same TU's _Deque_base::_M_initialize_map 0x0059AC9F (landed); the deque constructor 0x0059B039 that calls it is used by the landed NUISystem::CFrontEndManager members (ClearComponents 0x0059525D, ChangeStateFirstTime 0x005952C3, ...); Ego_r.pdb CFrontEndManager::m_stackScreens is stack<NUISystem::CComponent*> (the callee's landed source places it in the CFrontEndManager screen-stack module).
// Callees: _Deque_base::_M_initialize_map(size_t) 0x0059AC9F.
// Shape (family M069, representative 0x00493BF4): STLport 4.6 `_Deque_base(const allocator_type& __a, size_t __num_elements)
//   : _M_start(), _M_finish(), _M_map(__a, 0), _M_map_size(__a, 0) { _M_initialize_map(__num_elements); }` -- ten zero
//   stores (two {cur, first, last, node} iterators, the map pointer and size proxies), n pushed from its slot; size TU.
#include "fable_compiler.h"
#include "stlport/fable_deque.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s", on)
namespace std { template <> void _Deque_base<NUISystem::CComponent*, allocator<NUISystem::CComponent* > >::_M_initialize_map(size_t count); }   // 0x0059AC9F
template std::_Deque_base<NUISystem::CComponent*, std::allocator<NUISystem::CComponent* > >::_Deque_base(const std::allocator<NUISystem::CComponent* >&, size_t);
