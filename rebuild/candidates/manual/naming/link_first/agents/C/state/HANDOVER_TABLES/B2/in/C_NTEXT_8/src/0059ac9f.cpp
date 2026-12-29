// std::_Deque_base<CComponent*>::_M_initialize_map(unsigned int) -- size and allocate the block map for n elements, create the blocks and point start/finish at them
// Leaf: ?_M_initialize_map@?$_Deque_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@IAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059AC9F, 150 bytes, `ret 4` (thiscall: num_elements).
// Callees: malloc @ 0x00BFEA0E (the map allocator's allocate, inline), _Deque_base::_M_create_nodes(nstart, nfinish)
// @ 0x0059AA43 (out of line). Only caller 0x0059AF1F (the deque constructor of the CFrontEndManager screen stack,
// next to the landed _M_increment 0x0059AAF9 / _M_decrement 0x0059AC41 / _M_pop_back_aux 0x0059AD35), hence CComponent*.
// Label: the catalog "String_InitializeBuffer" is wrong: the body is STLport 4.x `_Deque_base::_M_initialize_map`:
// num_nodes = n / 32 + 1, map_size = max(8, num_nodes + 2) through the const-reference `(max)` (the two temporaries
// in the frame, `lea` select), map = allocate(map_size), nstart = map + (map_size - num_nodes) / 2, nfinish =
// nstart + num_nodes, _M_create_nodes, start/finish `_M_set_node`, start.cur = start.first, finish.cur =
// finish.first + n % 32. No `_STLP_TRY` (exceptions off).
// Layout: _M_start +0x00, _M_finish +0x10 ({cur, first, last, node}), _M_map +0x20, _M_map_size +0x24 (both
// `_STLP_alloc_proxy` words).
// Shape: frame-pointer size TU (`leave`, `push 8 ; pop ecx`): `optimize("y", off)` + `optimize("s", on)`.
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "fable_compiler.h"
#include "stlport/fable_deque.h"
namespace NUISystem { class CComponent; }
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace std { template <> void _Deque_base<NUISystem::CComponent*, allocator<NUISystem::CComponent* > >::_M_create_nodes(NUISystem::CComponent*** first, NUISystem::CComponent*** last); }   // 0x0059AA43
template void std::_Deque_base<NUISystem::CComponent*, std::allocator<NUISystem::CComponent* > >::_M_initialize_map(size_t);
