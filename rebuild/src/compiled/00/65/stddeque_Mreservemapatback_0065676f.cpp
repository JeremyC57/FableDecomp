// std::deque::_M_reserve_map_at_back(size_t __nodes_to_add) -- (<std::pair<CCharString, long>>) make room in the node map for n more nodes at the back
// Leaf: ?_M_reserve_map_at_back@?$deque@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@IAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065676F, 38 bytes, thiscall, `ret 4`.
// Identity (proven): it calls deque<std::pair<CCharString, long>>::_M_reallocate_map 0x00656082 (family M070, same TU: 0x80-byte nodes (16 eight-byte elements); its caller chain is _M_reserve_map_at_back 0x0065676F <- _M_push_back_aux_v 0x006569DA, which copies through pair<CCharString, long>'s copy constructor 0x0050B7B0 (NPlayerGui::CDrawGuildSeal::Messages, Ego_r.pdb queue<pair<CCharString, long> >)); its caller is
//   that deque's _M_push_back_aux_v 0x006569DA.
// Form: as row 0x0059B4D8 (the same template function), shared headers.
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_deque.h"
#pragma optimize("s", on)
template void std::deque<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > >::_M_reserve_map_at_back(unsigned int);
