// std::deque::_M_reallocate_map(size_t __nodes_to_add, bool __add_at_front) -- (<std::pair<CCharString, long>>) grow or recentre the node map, then re-point start and finish
// Leaf: ?_M_reallocate_map@?$deque@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@IAEXI_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656082, 251 bytes, thiscall, `ret 8`.
// Identity (proven): 0x80-byte nodes (16 eight-byte elements); its caller chain is _M_reserve_map_at_back 0x0065676F <- _M_push_back_aux_v 0x006569DA, which copies through pair<CCharString, long>'s copy constructor 0x0050B7B0 (NPlayerGui::CDrawGuildSeal::Messages, Ego_r.pdb queue<pair<CCharString, long> >).
// Callees: std::__copy_trivial 0x00405BA0, std::__copy_trivial_backward 0x00405BC0 (both `__fastcall`, out of line in
//   this size TU), malloc 0x00BFEA0E, free 0x00BFEA14.
// Shape (family M070, representative 0x00493D30): STLport 4.6 _deque.c `_M_reallocate_map`; frame-pointer size TU
//   (`optimize("y", off)` + `("s", on)`): new_map_size / new_map in the two frame words, `(max)` by reference (the
//   `lea edx,[ebp+8]` select), the map allocator's allocate/deallocate and `_M_set_node` inline.
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_deque.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace std {
void* __fastcall __copy_trivial_backward(const void* __first, const void* __last, void* __result);   // 0x00405BC0
template <class _Tp, class _Alloc>
void deque<_Tp, _Alloc>::_M_reallocate_map(typename deque<_Tp, _Alloc>::size_type __nodes_to_add, bool __add_at_front)
{
    size_type __old_num_nodes = this->_M_finish._M_node - this->_M_start._M_node + 1;
    size_type __new_num_nodes = __old_num_nodes + __nodes_to_add;

    _Tp** __new_nstart;
    if (this->_M_map_size._M_data > 2 * __new_num_nodes) {
        __new_nstart = this->_M_map._M_data + (this->_M_map_size._M_data - __new_num_nodes) / 2
                       + (__add_at_front ? __nodes_to_add : 0);
        if (__new_nstart < this->_M_start._M_node)
            __copy_trivial(this->_M_start._M_node, this->_M_finish._M_node + 1, __new_nstart);
        else
            __copy_trivial_backward(this->_M_start._M_node, this->_M_finish._M_node + 1,
                                    __new_nstart + __old_num_nodes);
    } else {
        size_type __new_map_size =
            this->_M_map_size._M_data + (max)(this->_M_map_size._M_data, __nodes_to_add) + 2;

        _Tp** __new_map = this->_M_map.allocate(__new_map_size);
        __new_nstart = __new_map + (__new_map_size - __new_num_nodes) / 2
                       + (__add_at_front ? __nodes_to_add : 0);
        __copy_trivial(this->_M_start._M_node, this->_M_finish._M_node + 1, __new_nstart);
        this->_M_map.deallocate(this->_M_map._M_data, this->_M_map_size._M_data);

        this->_M_map._M_data = __new_map;
        this->_M_map_size._M_data = __new_map_size;
    }

    this->_M_start._M_set_node(__new_nstart);
    this->_M_finish._M_set_node(__new_nstart + __old_num_nodes - 1);
}
template void deque<std::pair<CCharString, long>, allocator<std::pair<CCharString, long> > >::_M_reallocate_map(unsigned int, bool);
}