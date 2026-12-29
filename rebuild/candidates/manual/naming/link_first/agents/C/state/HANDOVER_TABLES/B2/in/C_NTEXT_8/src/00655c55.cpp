// std::_Deque_base::_Deque_base(const allocator<std::pair<CCharString, long>>& __a, size_t __num_elements) -- (<std::pair<CCharString, long>>) empty iterators and map, then size the map for n elements
// Leaf: ??0?$_Deque_base@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@VCCharString@@J@std@@@1@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655C55, 49 bytes, thiscall, `ret 8`.
// Identity (proven): it calls the same TU's _Deque_base::_M_initialize_map 0x00655516 (landed); the deque constructor 0x00656D0B that calls it is called by NPlayerGui::CDrawGuildSeal::CDrawGuildSeal 0x00651904: Ego_r.pdb CDrawGuildSeal::Messages is queue<pair<CCharString, long> >; the same TU's _M_push_back_aux_v 0x006569DA copies through pair<CCharString, long>'s copy constructor 0x0050B7B0 (the landed push_back 0x00656E0C). The landed _M_initialize_map 0x00655516 names the 8-byte element C2DVector (a guess) -- corrected here.
// Callees: _Deque_base::_M_initialize_map(size_t) 0x00655516.
// Shape (family M069, representative 0x00493BF4): STLport 4.6 `_Deque_base(const allocator_type& __a, size_t __num_elements)
//   : _M_start(), _M_finish(), _M_map(__a, 0), _M_map_size(__a, 0) { _M_initialize_map(__num_elements); }` -- ten zero
//   stores (two {cur, first, last, node} iterators, the map pointer and size proxies), n pushed from its slot; size TU.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include "stlport/fable_deque.h"
#include "fable_string.h"
typedef std::pair<CCharString, long> CStringLongPair;
#pragma optimize("s", on)
namespace std { template <> void _Deque_base<CStringLongPair, allocator<CStringLongPair > >::_M_initialize_map(size_t count); }   // 0x00655516
template std::_Deque_base<CStringLongPair, std::allocator<CStringLongPair > >::_Deque_base(const std::allocator<CStringLongPair >&, size_t);
