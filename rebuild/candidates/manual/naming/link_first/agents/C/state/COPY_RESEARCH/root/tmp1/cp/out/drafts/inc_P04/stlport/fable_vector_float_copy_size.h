#ifndef FABLE_STLPORT_VECTOR_FLOAT_COPY_SIZE_H
#define FABLE_STLPORT_VECTOR_FLOAT_COPY_SIZE_H
// std::vector<float>'s copy constructor as Fable.exe holds it: 0x00477428, 56 bytes, from a unit compiled for size. It calls
// _Vector_base<float>(n, a) 0x00450E3A and __uninitialized_copy<const float*, float*> 0x0045EFE5; callers compiled for speed expand all three.
// The STLport 4.6 text: vector(const vector& x) : _Vector_base(x.size(), x.get_allocator()) { _M_finish = uninitialized_copy(first, last, start); }
// Include it before the first use of vector<float>'s copy constructor and before any optimize pragma of the source (the restore is
// optimize("",on)). Fidelity: scaffolding, not retail: which unit a pick-any copy came from is a link-order fact.
#if !defined(FABLE_RETAIL_PALETTE_VECTOR_BASE_SIZE_PASS30) && !defined(FABLE_RETAIL_STLP_VECTOR_BASE_FLOAT_SIZE_BODY)
#define FABLE_RETAIL_STLP_VECTOR_BASE_FLOAT_SIZE_BODY
#endif
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
// Inline-budget: optimize("s") round these members -- 0x00477428, 0x00450E3A, 0x0045EFE5 are size code
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
namespace std {
// Inline-budget: FABLE_FORCEINLINE on the two tag-forwarding helpers -- the size-mode bodies of 0x0045EFE5 and 0x00477428 hold no call to them.
FABLE_FORCEINLINE void* __copy_trivial_float_range(const void* first, const void* last, void* result)
{
    return last == first ? result
        : ((char*)memmove(result, first, (const char*)last - (const char*)first)) + ((const char*)last - (const char*)first);
}
#ifndef FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
template<class I, class O> O FABLE_FASTCALL __uninitialized_copy(I first, I last, O result, const __true_type&);   // the two-iterator STLport signature
#endif
template<> inline float* FABLE_FASTCALL __uninitialized_copy<const float*, float*>(const float* first, const float* last, float* result, const __true_type&)
{
    return (float*)__copy_trivial_float_range(first, last, result);
}
FABLE_FORCEINLINE float* uninitialized_copy(const float* first, const float* last, float* result)
{
    return __uninitialized_copy<const float*, float*>(first, last, result, __true_type());
}
template<> inline vector<float>::vector(const vector<float>& x) : _Vector_base<float, allocator<float> >(x.size(), x.get_allocator())
{
    this->_M_finish = uninitialized_copy((const float*)x._M_start, (const float*)x._M_finish, this->_M_start);
}
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
