#ifndef FABLE_STLPORT_VECTOR_LONG_SPEED_H
#define FABLE_STLPORT_VECTOR_LONG_SPEED_H
// std::vector<long>'s range erase 0x00440590, _M_insert_overflow 0x00440990, _M_fill_insert 0x00440F00 and resize 0x004428F0 as Fable.exe holds them: speed code,
// for a unit that is compiled for size (row 0x005C71AA). VC7.1 gives a member template the mode at the end of the file, an explicit specialization the mode at its
// definition. The text is that of stlport/fable_containers.h, with uninitialized_fill_n and copy_backward written out in _M_fill_insert.
// Inline-budget: noinline on fill<long*, long> -- 0x00440F00 calls it twice; on resize only where the unit keeps resize out of line.
// Include it after the row's defines and before its optimize("s", on). Fidelity: scaffolding, not retail: which unit a pick-any copy came from is a link-order fact.
#define FABLE_RETAIL_STLP_INVENTORY_LONG_OWNERS_PASS27   // erase, _M_insert_overflow
#define FABLE_RETAIL_STLP_FILL_NOINLINE                  // 0x00440F00 calls fill<long*, long> 0x0043DF80
#include "rebuild_abi.h"
#include "fable_compiler.h"
#ifdef _MSC_VER
#pragma optimize("ty", on)     // speed code also in a unit whose command line is /O1 (row 0x005F6793)
#endif
#include "stlport/fable_containers.h"
namespace std {
template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
void FABLE_FASTCALL fill<long*, long>(long* first, long* last, const long& x)   // 0x0043DF80
{
    for (; first != last; ++first)
        *first = x;
}
template<> inline void vector<long>::_M_fill_insert(iterator position, size_type n, const long& x)
{
    if (n != 0) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= n) {
            long x_copy = x;
            const size_type elems_after = this->_M_finish - position;
            iterator old_finish = this->_M_finish;
            if (elems_after > n) {
                __copy_trivial(this->_M_finish - n, this->_M_finish, this->_M_finish);
                this->_M_finish += n;
                const int num = (const char*)(old_finish - n) - (const char*)position;   // copy_backward
                if (num > 0)
                    memmove((char*)old_finish - num, position, num);
                fill(position, position + n, x_copy);
            } else {
                iterator cur = this->_M_finish;
                for (size_type count = n - elems_after; count > 0; --count, ++cur)
                    *cur = x_copy;
                this->_M_finish += n - elems_after;
                __copy_trivial(position, old_finish, this->_M_finish);
                this->_M_finish += elems_after;
                fill(position, old_finish, x_copy);
            }
        } else
            _M_insert_overflow(position, x, _IsPODType(), n, false);
    }
}
// Inline-budget: noinline (existing opt-in _VECTOR_RESIZE_OUTOFLINE) on resize 0x004428F0 -- the speed copies of row 0x005C71AA hold and get this call.
template<> inline
#ifdef FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#ifdef _MSC_VER
__declspec(noinline)
#endif
#endif
void vector<long>::resize(size_type n, const long& x)
{
    if (n < size())
        erase(begin() + n, end());
    else
        _M_fill_insert(end(), n - size(), x);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
