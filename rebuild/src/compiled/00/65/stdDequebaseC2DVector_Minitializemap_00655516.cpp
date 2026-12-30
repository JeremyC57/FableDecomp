// std::_Deque_base<pair<CCharString, long> >::_M_initialize_map(unsigned int) -- size and allocate the block map for n elements, create the blocks and point start/finish at them
// Leaf: ?_M_initialize_map@?$_Deque_base@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@IAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655516, 150 bytes, `ret 4` (thiscall: num_elements).
// Callees: malloc @ 0x00BFEA0E (the map allocator's allocate, inline), _Deque_base::_M_create_nodes(nstart, nfinish)
// @ 0x00654E46 (out of line, landed: one 128-byte block per map slot, `push 80h`).
// Label: the catalog "CEngineInterpolationInfo_Initialize" is propagated: the body is STLport 4.x
// `_Deque_base::_M_initialize_map` for an 8-byte element (`shr ebx,4`: 16 elements per 128-byte block; `n & 0xf` for
// the finish cursor). The element is pair<CCharString, long>: the only caller is the constructor 0x00655C55 of that deque.
// Shape: num_nodes = n / 16 + 1, map_size = max(8, num_nodes + 2) through the const-reference `(max)` (8 in [ebp-8],
// num_nodes + 2 in [ebp-4], `lea` select on `ja`), map = allocate(map_size), nstart = map + (map_size - num_nodes) / 2,
// nfinish = nstart + num_nodes, _M_create_nodes, start/finish `_M_set_node`, start.cur = start.first, finish.cur =
// finish.first + n % 16. No `_STLP_TRY` (exceptions off).
// Layout: _M_start +0x00, _M_finish +0x10 ({cur, first, last, node}), _M_map +0x20, _M_map_size +0x24 (both
// `_STLP_alloc_proxy` words).
// Opt: frame-pointer size TU (`leave`, `push 8 ; pop ecx`): `optimize("y", off)` + `optimize("s", on)`; same body as
// the landed 0x0059AC9F (deque<CComponent*>) with the element changed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "fable_compiler.h"
#include "stlport/fable_deque.h"
#include "fable_string.h"
typedef std::pair<CCharString, long> CStringLongPair;
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace std { template <> void _Deque_base<CStringLongPair, allocator<CStringLongPair > >::_M_create_nodes(CStringLongPair** first, CStringLongPair** last); }   // 0x00654E46
template void std::_Deque_base<CStringLongPair, std::allocator<CStringLongPair > >::_M_initialize_map(size_t);
