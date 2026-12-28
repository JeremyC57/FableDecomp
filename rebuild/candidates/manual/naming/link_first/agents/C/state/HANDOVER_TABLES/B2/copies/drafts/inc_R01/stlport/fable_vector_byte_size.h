#ifndef FABLE_STLP_VECTOR_BYTE_SIZE_H
#define FABLE_STLP_VECTOR_BYTE_SIZE_H
// The members of std::vector<unsigned char> that Fable.exe keeps out of line are size-optimised code, from one size unit:
//   _M_insert_overflow 0x00485B6C, _M_fill_insert 0x00485F3A, resize(n) 0x004861DF (these with a frame pointer),
//   erase(first, last) 0x00485B18, resize(n, x) 0x00486189.
// A speed unit that uses them writes speed copies. This header gives the STLport 4.6 texts as explicit specializations in the mode of the
// homes; the unit's own code stays speed (the header ends with optimize("", on)). The unit is /Gr: __copy_trivial 0x00405BA0,
// __copy_trivial_backward 0x00405BC0 and fill 0x0047CE40 take ecx / edx (YI). Include it after the STLport and CArray headers, before the
// first use of the vector. No inline control: with noinline on these members VC7.1 treats the calls as opaque and the callers change.
#include "fable_compiler.h"
#ifndef FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#error "stlport/fable_vector_byte_size.h needs FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22"
#endif
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
namespace std {
template<> inline void vector<unsigned char>::_M_insert_overflow(iterator position, const unsigned char& x, const __true_type&, size_type fillLength, bool atEnd)
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    unsigned char* newStart = this->_M_end_of_storage.allocate(len);
    unsigned char* newFinish = (unsigned char*)__copy_trivial(this->_M_start, position, newStart);
    fill(newFinish, newFinish + fillLength, x);
    newFinish += fillLength;
    if (!atEnd)
        newFinish = (unsigned char*)__copy_trivial(position, this->_M_finish, newFinish);
    _M_clear();
    _M_set(newStart, newFinish, newStart + len);
}
template<> inline void vector<unsigned char>::_M_fill_insert(iterator position, size_type n, const unsigned char& x)
{
    if (n != 0) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= n) {
            value_type x_copy = x;
            const size_type elems_after = this->_M_finish - position;
            value_type* old_finish = this->_M_finish;
            if (elems_after > n) {
                __copy_trivial(this->_M_finish - n, this->_M_finish, this->_M_finish);
                this->_M_finish += n;
                __copy_trivial_backward(position, old_finish - n, old_finish);
                fill(position, position + n, x_copy);
            } else {
                fill(this->_M_finish, this->_M_finish + (n - elems_after), x_copy);
                this->_M_finish += n - elems_after;
                __copy_trivial(position, old_finish, this->_M_finish);
                this->_M_finish += elems_after;
                fill(position, old_finish, x_copy);
            }
        } else
            _M_insert_overflow(position, x, _IsPODType(), n, false);
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#pragma optimize("s", on)
#endif
template<> inline unsigned char* vector<unsigned char>::erase(iterator first, iterator last)
{
    unsigned char* result = (unsigned char*)__copy_trivial(last, this->_M_finish, first);
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
template<> inline void vector<unsigned char>::resize(size_type n, const unsigned char& x)
{
    if (n < size())
        erase(begin() + n, end());
    else
        _M_fill_insert(end(), n - size(), x);
}
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
template<> inline void vector<unsigned char>::resize(size_type n) { resize(n, value_type()); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
#endif
