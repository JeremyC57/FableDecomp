#ifndef FABLE_STLPORT_VECTOR_LONG_ASSIGN_SIZE_H
#define FABLE_STLPORT_VECTOR_LONG_ASSIGN_SIZE_H
// std::vector<long>::operator= as Fable.exe holds it: 0x00454886, 184 bytes, from a size-optimised unit with frame pointers. It calls
// _M_allocate_and_copy<const long*> 0x00454961, _M_clear 0x00440080 and __uninitialized_copy<const long*, long*> 0x0045493E.
// The text is STLport 4.6 _vector.c operator=. The body stays visible: callers see that it does not keep its argument.
// Include it before any optimize pragma of the source (the restore is optimize("",on)).
#ifndef FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_C
#endif
#define FABLE_RETAIL_STLP_TRUE_TAG_POD   // 0x00454907 zeroes the value-initialised tag byte
#include "fable_compiler.h"
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22   // _M_allocate_and_copy is protected, as in STLport (the name of 0x00454961 says so)
#endif
#ifndef FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27   // Inline-budget: allocator::allocate is forced inline -- 0x00454961 holds it (malloc call at 0x00454970)
#endif
#include "stlport/fable_containers.h"
namespace std {
#ifndef FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
template<class I, class O> O FABLE_FASTCALL __uninitialized_copy(I first, I last, O result, const __true_type&);   // the two-iterator STLport signature
#endif
template<> long* FABLE_FASTCALL __uninitialized_copy<const long*, long*>(const long* first, const long* last, long* result, const __true_type&);
// Inline-budget: FABLE_FORCEINLINE on the trivial-copy helpers -- 0x00454886 holds both (memmove calls at 0x004548E6, 0x004548FC).
FABLE_FORCEINLINE void* __copy_trivial_long_assign(const void* first, const void* last, void* result)
{
    return (last == first) ? result :
        ((char*)memmove(result, first, ((const char*)last - (const char*)first))) + ((const char*)last - (const char*)first);
}
FABLE_FORCEINLINE long* __copy_ptrs_long_assign(const long* first, const long* last, long* result, const __true_type&)
{
    return (long*)__copy_trivial_long_assign(first, last, result);
}
FABLE_FORCEINLINE __true_type __cdecl _Is_POD_long(long*) { return __true_type(); }
// Inline-budget: optimize("s")/("y", off) round these members -- 0x00454886, 0x00454961 are size code with frame pointers
#ifdef _MSC_VER
#pragma optimize("y",off)
#pragma optimize("s",on)
#pragma auto_inline(off)   // Inline-budget: the callers call 0x00454886
#endif
template<> template<> inline long* vector<long>::_M_allocate_and_copy<const long*>(size_type n, const long* first, const long* last)   // 0x00454961
{
    long* start = this->_M_end_of_storage.allocate(n);
    __true_type pod;
    __uninitialized_copy<const long*, long*>(first, last, start, pod);
    return start;
}
template<> inline
vector<long>& vector<long>::operator=(const vector<long>& x)
{
    if (&x != this) {
        const size_type xlen = x.size();
        if (xlen > capacity()) {
            long* tmp = _M_allocate_and_copy(xlen, (const long*)x._M_start + 0, (const long*)x._M_finish + 0);
#ifdef _MSC_VER
#pragma inline_depth(0)   // Inline-budget: 0x004548C2 calls _M_clear 0x00440080
#endif
            _M_clear();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            this->_M_start = tmp;
            this->_M_end_of_storage._M_data = this->_M_start + xlen;
        } else if (size() >= xlen) {
            long* i = __copy_ptrs_long_assign((const long*)x._M_start + 0, (const long*)x._M_finish + 0, this->_M_start, _IsPODType());
            _Destroy(i, this->_M_finish);
        } else {
            __copy_ptrs_long_assign((const long*)x._M_start, (const long*)x._M_start + size(), this->_M_start, _IsPODType());
            __uninitialized_copy<const long*, long*>((const long*)x._M_start + size(), (const long*)x._M_finish + 0, this->_M_finish, _Is_POD_long(this->_M_finish));
        }
        this->_M_finish = this->_M_start + xlen;
    }
    return *this;
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#pragma optimize("",on)
#endif
}
#endif
