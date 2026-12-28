#ifndef FABLE_STLP_VECTOR_BOOL_FILL_CTOR_SIZE_H
#define FABLE_STLP_VECTOR_BOOL_FILL_CTOR_SIZE_H
// std::vector<bool>::vector(n, value, allocator) 0x00451583 (49 bytes, frame pointer) and its _Vector_base<bool>(n, allocator) 0x00450CCC
// (46 bytes): size-optimised in Fable.exe. STLport 4.6 text as explicit specializations in the mode of the homes, for a speed unit whose
// other vectors call __copy_trivial 0x00405BA0 (FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26 forces that helper inline in the whole unit).
// Include it after the STLport headers, before the first use of vector<bool>; it ends with optimize("", on). Not with that switch.
// The three fill helpers of bool stand here in the same mode as well: 0x00451583 expands their loop (0x0045159C), and without them the unit gets one
// more wrong (unused) copy. No inline control is needed: plain inline gives the same bytes in 0x00B3C5D0 and 0x00B3BE10.
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline bool* fill_n(bool* first, unsigned int n, const bool& x)
{
    for (; n > 0; --n, ++first)
        *first = x;
    return first;
}
template<> inline bool* __uninitialized_fill_n(bool* first, unsigned int n, const bool& x, const __true_type&) { return fill_n(first, n, x); }
template<> inline bool* uninitialized_fill_n(bool* first, unsigned int n, const bool& x) { return __uninitialized_fill_n(first, n, x, __true_type()); }
template<> inline _Vector_base<bool, allocator<bool> >::_Vector_base(size_t n, const allocator<bool>& a)
    : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
{
    _M_start = _M_end_of_storage.allocate(n);
    _M_finish = _M_start;
    _M_end_of_storage._M_data = _M_start + n;
}
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
template<> inline vector<bool>::vector(size_type n, const bool& value, const allocator<bool>& a)
    : _Vector_base<bool, allocator<bool> >(n, a)
{
    this->_M_finish = uninitialized_fill_n(this->_M_start, n, value);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
