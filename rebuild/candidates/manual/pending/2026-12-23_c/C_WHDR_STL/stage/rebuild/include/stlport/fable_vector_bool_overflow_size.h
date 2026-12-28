#ifndef FABLE_STLP_VECTOR_BOOL_OVERFLOW_SIZE_H
#define FABLE_STLP_VECTOR_BOOL_OVERFLOW_SIZE_H
// std::vector<bool>::_M_insert_overflow(bool*, const bool&, const __true_type&, size_t, bool) 0x00467831, 177 bytes
// (STLport 4.6 _vector.c): the instance Fable.exe keeps is size-optimised with a frame pointer and has allocate, both POD copies and fill_n
// expanded; the calling units call __copy_trivial 0x00405BA0 or are speed code. This is the STLport text as an explicit specialization in
// the mode of the home. Include it after the STLport headers, before the first use of vector<bool>; it ends with optimize("", on), so
// a unit's own optimize pragma stands below it. Not with FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26 (same helper specializations).
// Inline-budget: FABLE_FORCEINLINE on __copy_ptrs<bool*,bool*> and fill_n<bool*> -- 0x00467831 expands them
//   (0x0046786C / 0x004678A3 memmove, 0x0046788B the fill loop); without it the copy calls them.
#ifdef FABLE_STLP_VECTOR_BOOL_GROW_SIZE_H          // both define vector<bool>::_M_insert_overflow
#ifdef _MSC_VER   // cl 13.10 under Wine hangs on #error and prints nothing; C2065 ends at once and prints the name
typedef char FableStlpVectorBoolOverflowSizeNotBoth[not_together_with_fable_vector_bool_grow_size_h];
#else
#error "stlport/fable_vector_bool_overflow_size.h and stlport/fable_vector_bool_grow_size.h define the same member: only one of them"
#endif
#endif
#include "fable_compiler.h"
#include <string.h>
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
namespace std {
template<> inline bool* allocator<bool>::allocate(size_t n, const void*) { return n != 0 ? (bool*)malloc(n * sizeof(bool)) : 0; }
template<> FABLE_FORCEINLINE bool* __copy_ptrs<bool*, bool*>(bool* first, bool* last, bool* result, const __true_type&)
{
    // __copy_trivial (_algobase.h)
    return last == first ? result : (bool*)((char*)memmove(result, first, (const char*)last - (const char*)first) + ((const char*)last - (const char*)first));
}
template<> FABLE_FORCEINLINE bool* fill_n(bool* first, unsigned int n, const bool& x)
{
    for (; n > 0; --n, ++first)
        *first = x;
    return first;
}
template<> inline void vector<bool>::_M_insert_overflow(iterator position, const bool& x, const __true_type&, size_type fillLength, bool atEnd)
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    bool* newStart = this->_M_end_of_storage.allocate(len);
    bool* newFinish = __copy_ptrs(this->_M_start, position, newStart, __true_type());
    newFinish = fill_n(newFinish, fillLength, x);
    if (!atEnd)
        newFinish = __copy_ptrs(position, this->_M_finish, newFinish, __true_type());
    _M_clear();
    _M_set(newStart, newFinish, newStart + len);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
