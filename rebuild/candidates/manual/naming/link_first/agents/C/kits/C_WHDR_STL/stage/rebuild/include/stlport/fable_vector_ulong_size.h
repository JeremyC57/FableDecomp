#ifndef FABLE_STLP_VECTOR_ULONG_SIZE_H
#define FABLE_STLP_VECTOR_ULONG_SIZE_H
// The members of std::vector<unsigned long> that Fable.exe keeps out of line are size-optimised code:
//   _M_insert_overflow 0x00464ACE and erase(first, last) 0x0046496F (these with a frame pointer), resize(n, x) 0x00464931.
// STLport 4.6 text as explicit specializations in the mode of the homes, for a speed unit whose OTHER vectors call __copy_trivial 0x00405BA0:
// the switches FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 / _STLP_VECTOR_ULONG_ERASE_COPY_PASS27 force that helper inline for every
// element type, this header for unsigned long alone. Not together with those switches or _STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS.
// Include it after the STLport headers, before the first use of the vector; it ends with optimize("", on).
// _M_fill_insert 0x004649A3 is not here (its zero store of the tag is not reproduced while _M_insert_overflow is visible).
// Inline-budget: FABLE_FORCEINLINE on allocate, __copy_ptrs and fill_n of unsigned long -- 0x00464ACE expands them (malloc 0x00464AFD,
//   memmove 0x00464B21 / 0x00464B59, the fill loop 0x00464B32), 0x0046496F the copy.
// Inline-budget: auto_inline(off) round resize -- called in Fable.exe (0x00B3C8CA, 0x00B3C4B0's first call), its body in sight for the callers;
//   without it 0x00B3C5D0 expands it (1,425 bytes for 1,363).
#include "fable_compiler.h"
#include <string.h>
#include "stlport/fable_containers.h"
namespace std {
template<> FABLE_FORCEINLINE unsigned long* allocator<unsigned long>::allocate(size_t n, const void*) { return n != 0 ? (unsigned long*)malloc(n * sizeof(unsigned long)) : 0; }
template<> FABLE_FORCEINLINE unsigned long* __copy_ptrs<unsigned long*, unsigned long*>(unsigned long* first, unsigned long* last, unsigned long* result, const __true_type&)
{
    // __copy_trivial (_algobase.h)
    return last == first ? result : (unsigned long*)((char*)memmove(result, first, (const char*)last - (const char*)first) + ((const char*)last - (const char*)first));
}
template<> FABLE_FORCEINLINE unsigned long* fill_n(unsigned long* first, unsigned int n, const unsigned long& x)
{
    for (; n > 0; --n, ++first)
        *first = x;
    return first;
}
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> inline void vector<unsigned long>::_M_insert_overflow(iterator position, const unsigned long& x, const __true_type&, size_type fillLength, bool atEnd)
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    unsigned long* newStart = this->_M_end_of_storage.allocate(len);
    unsigned long* newFinish = __copy_ptrs(this->_M_start, position, newStart, __true_type());
    newFinish = fill_n(newFinish, fillLength, x);
    if (!atEnd)
        newFinish = __copy_ptrs(position, this->_M_finish, newFinish, __true_type());
    _M_clear();
    _M_set(newStart, newFinish, newStart + len);
}
template<> inline unsigned long* vector<unsigned long>::erase(iterator first, iterator last)
{
    iterator result = __copy_ptrs(last, this->_M_finish, first, _IsPODType());
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
#ifdef _MSC_VER
#pragma optimize("y", on)
#endif
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
template<> inline void vector<unsigned long>::resize(size_type n, const unsigned long& x)
{
    if (n < size())
        erase(begin() + n, end());
    else
        _M_fill_insert(end(), n - size(), x);
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
