// std::vector<CRGBColour>::_M_fill_insert(position, n, x) -- STLport 4.6 _vector.c: insert n copies of x at position: slide the tail inside the spare room, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@QAEXPAVCRGBColour@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469012, 311 bytes, thiscall `ret 0Ch`; size TU with a frame pointer.
// Identity (proven): the landed 0x00468FA5 calls it under this name.
// Callees: std::_Construct<CRGBColour, CRGBColour> 0x0045BB8F, uninitialized_fill_n 0x00469149, _M_insert_overflow 0x0046916B.
// Form: the member of vector<CRGBColour> of stlport/fable_containers.h, element engine/CRGBColour.h, with the shared body written out in the row; it had a vector of its own.
//   Retail expands the backward copy of the tail in this size TU (the loop at the end of the first arm, no call), and the shared body calls
//   std::__copy_backward_ptrs there, which cl keeps out of line under /Os. So the body below has STLport's counted loop in that place.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_CRGBCOLOUR_FORCEINLINE_COPY
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
namespace std {
template <class _Tp, class _Alloc> void vector<_Tp, _Alloc>::_M_fill_insert(iterator position, size_type n, const _Tp& x)
{
    if (n != 0) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= n) {
            _Tp x_copy = x;
            const size_type elems_after = this->_M_finish - position;
            _Tp* old_finish = this->_M_finish;
            if (elems_after > n) {
                __uninitialized_copy(this->_M_finish - n, this->_M_finish, this->_M_finish, _IsPODType());
                this->_M_finish += n;
                _Tp* result = old_finish;
                _Tp* last = old_finish - n;
                for (int count = last - position; count > 0; --count) *--result = *--last;
                fill(position, position + n, x_copy);
            } else {
                uninitialized_fill_n(this->_M_finish, n - elems_after, x_copy);
                this->_M_finish += n - elems_after;
                __uninitialized_copy(position, old_finish, this->_M_finish, _IsPODType());
                this->_M_finish += elems_after;
                fill(position, old_finish, x_copy);
            }
        } else {
            _M_insert_overflow(position, x, _IsPODType(), n, false);
        }
    }
}
}
template void std::vector<CRGBColour>::_M_fill_insert(CRGBColour*, unsigned int, const CRGBColour&);
