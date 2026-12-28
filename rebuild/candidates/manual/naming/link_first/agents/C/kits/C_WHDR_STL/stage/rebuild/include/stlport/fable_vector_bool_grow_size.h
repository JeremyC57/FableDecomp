#ifndef FABLE_STLP_VECTOR_BOOL_GROW_SIZE_H
#define FABLE_STLP_VECTOR_BOOL_GROW_SIZE_H
// The growth members of std::vector<bool> (a plain byte vector in retail) that Fable.exe keeps out of line are size-optimised code from
// one /Gr size unit: _M_fill_insert 0x004676EF and _M_insert_overflow 0x00467831; the former calls __uninitialized_copy<bool*, bool*>
// 0x0046780E (YI: ecx / edx), which is only declared here. A speed unit that uses them writes speed copies. This header gives the
// STLport 4.6 texts as explicit specializations in the mode of the homes; it ends with optimize("", on), the unit's own code stays speed.
// For /Gr units. Included by stlport/fable_containers.h under FABLE_RETAIL_STLP_BOOL_VECTOR_GROW_SIZE_OWNERS (it must stand before the
// resize of FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26). It needs
//   FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22   STLport's two-iterator signature of the copy, the name of 0x0046780E;
//   FABLE_RETAIL_STLP_TRUE_TAG_POD                       the value-initialised tag that 0x004676EF stores before its three calls.
// Both bodies stay visible: with _M_insert_overflow only declared the row 0x00AC2BE0 changes (VC7.1 then takes the vector for captured).
#include "fable_compiler.h"
#if !defined(FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22) || !defined(FABLE_RETAIL_STLP_TRUE_TAG_POD)
#ifdef _MSC_VER   // cl 13.10 under Wine hangs on #error and prints nothing; C2065 ends at once and prints the name
typedef char FableStlpVectorBoolGrowSizeGuard[FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22_and_TRUE_TAG_POD_are_needed];
#else
#error "stlport/fable_vector_bool_grow_size.h needs FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22 and FABLE_RETAIL_STLP_TRUE_TAG_POD"
#endif
#endif
#ifdef FABLE_STLP_VECTOR_BOOL_OVERFLOW_SIZE_H      // both define vector<bool>::_M_insert_overflow
#ifdef _MSC_VER
typedef char FableStlpVectorBoolGrowSizeNotBoth[not_together_with_fable_vector_bool_overflow_size_h];
#else
#error "stlport/fable_vector_bool_grow_size.h and stlport/fable_vector_bool_overflow_size.h define the same member: only one of them"
#endif
#endif
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
// Inline-budget: FABLE_FORCEINLINE on the two memmove helpers -- both homes hold memmove in place; a size unit calls the helpers without it
//   (0x00467831 is then 133 bytes, 0x004676EF 275). The other helpers are plain inline.
FABLE_FORCEINLINE void* __copy_trivial_bool_grow(const void* first, const void* last, void* result)
{
    return (last == first) ? result
        : ((char*)memmove(result, first, (const char*)last - (const char*)first)) + ((const char*)last - (const char*)first);
}
FABLE_FORCEINLINE void* __copy_trivial_backward_bool_grow(const void* first, const void* last, void* result)
{
    const ptrdiff_t num = (const char*)last - (const char*)first;
    return (num > 0) ? memmove((char*)result - num, first, num) : result;
}
inline const size_t& __max_bool_grow(const size_t& a, const size_t& b) { return a < b ? b : a; }
inline void __fill_bool_grow(bool* first, bool* last, const bool& val) { for (; first != last; ++first) *first = val; }
inline bool* __fill_n_bool_grow(bool* first, size_t n, const bool& val) { for (; n > 0; --n, ++first) *first = val; return first; }
// The tag goes on by value: when _M_insert_overflow does not read it, VC7.1 drops the zero store of 0x004676EF in front of that call.
inline bool* __uninitialized_fill_n_bool_grow(bool* first, size_t n, const bool& x, __true_type) { return __fill_n_bool_grow(first, n, x); }
inline __true_type __is_pod_bool_grow() { return __true_type(); }   // STLport _IsPOD<bool>::_Answer()
template<> bool* __uninitialized_copy(bool* first, bool* last, bool* result, const __true_type&);   // 0x0046780E
template<> inline void vector<bool>::_M_insert_overflow(iterator position, const bool& x, const __true_type&, size_type fillLength, bool atEnd);
template<> inline void vector<bool>::_M_fill_insert(iterator position, size_type n, const bool& x)   // 0x004676EF
{
    if (n != 0) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= n) {
            bool x_copy = x;
            const size_type elems_after = this->_M_finish - position;
            bool* old_finish = this->_M_finish;
            if (elems_after > n) {
                __uninitialized_copy(this->_M_finish - n, this->_M_finish, this->_M_finish, __is_pod_bool_grow());
                this->_M_finish += n;
                __copy_trivial_backward_bool_grow(position, old_finish - n, old_finish);
                __fill_bool_grow(position, position + n, x_copy);
            } else {
                __fill_n_bool_grow(this->_M_finish, n - elems_after, x_copy);
                this->_M_finish += n - elems_after;
                __uninitialized_copy(position, old_finish, this->_M_finish, __is_pod_bool_grow());
                this->_M_finish += elems_after;
                __fill_bool_grow(position, old_finish, x_copy);
            }
        } else
            _M_insert_overflow(position, x, _IsPODType(), n, false);
    }
}
template<> inline void vector<bool>::_M_insert_overflow(iterator position, const bool& x, const __true_type& tag, size_type fillLength, bool atEnd)   // 0x00467831
{
    const size_type oldSize = size();
    const size_type length = oldSize + __max_bool_grow(oldSize, fillLength);
    bool* newStart = length != 0 ? (bool*)malloc(length * sizeof(bool)) : 0;
    bool* newFinish = (bool*)__copy_trivial_bool_grow(this->_M_start, position, newStart);
    newFinish = __uninitialized_fill_n_bool_grow(newFinish, fillLength, x, tag);
    if (!atEnd)
        newFinish = (bool*)__copy_trivial_bool_grow(position, this->_M_finish, newFinish);
    if (this->_M_start != 0)
        free(this->_M_start);
    this->_M_start = newStart;
    this->_M_finish = newFinish;
    this->_M_end_of_storage._M_data = newStart + length;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
#endif
