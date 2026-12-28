#ifndef FABLE_STLPORT_VECTOR_C3DVECTOR_GROW_H
#define FABLE_STLPORT_VECTOR_C3DVECTOR_GROW_H
// std::vector<C3DVector>::_M_insert_overflow as Fable.exe holds it (0x0066E370, 270 bytes): the STLport 4.6 _vector.c text; the first
// __uninitialized_copy, the single _Construct and __uninitialized_fill_n are expanded, the last __uninitialized_copy is the call of 0x0066DDF0.
// Visible, never expanded in its callers: they need the body (it writes no memory of the caller but the vector). Include after
// stlport/fable_containers.h and engine/C3DVector.h, with FABLE_STLP_OUTOFLINE_UNINIT_COPY.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
namespace std {
// Inline-budget: FABLE_FORCEINLINE on the two construct loops -- 0x0066E370 holds both (0x0066E3BD, 0x0066E414) and calls only the last copy.
template<class I, class O> FABLE_FORCEINLINE O __uninitialized_copy_grow_head(I first, I last, O result)
{
    O cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
template<class O, class N, class T> FABLE_FORCEINLINE O __uninitialized_fill_n_grow(O first, N n, const T& x)
{
    O cur = first;
    for (; n > 0; --n, ++cur)
        _Construct(&*cur, x);
    return cur;
}
template<> inline
#ifdef _MSC_VER
__declspec(noinline)   // Inline-budget: noinline -- the callers (row 0x007DDA30) call 0x0066E370
#endif
void vector<C3DVector>::_M_insert_overflow(iterator position, const C3DVector& x, const __false_type&, size_type fill_len, bool atend)
{
    const size_type old_size = size();
    const size_type len = old_size + (max)(old_size, fill_len);
    iterator new_start = this->_M_end_of_storage.allocate(len);
    iterator new_finish = new_start;
    new_finish = __uninitialized_copy_grow_head(this->_M_start, position, new_start);
    if (fill_len == 1) {
        _Construct(new_finish, x);
        ++new_finish;
    } else
        new_finish = __uninitialized_fill_n_grow(new_finish, fill_len, x);
    if (!atend)
        new_finish = __uninitialized_copy(position, this->_M_finish, new_finish, __false_type());
    _M_clear();
    _M_set(new_start, new_finish, new_start + len);
}
}
#endif
