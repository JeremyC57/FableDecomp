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
// Inline-budget: FABLE_FORCEINLINE on the copy helper -- the size-mode body of 0x0045EFE5 holds no call to it.
// The constructors name their arguments (last read first, as 0x00477428 does) instead of a second forwarding overload of uninitialized_copy /
// uninitialized_fill_n: one more inline function in the unit changes the own bytes of row 0x00678760.
FABLE_FORCEINLINE void* __copy_trivial_float_range(const void* first, const void* last, void* result)
{
    return last == first ? result
        : ((char*)memmove(result, first, (const char*)last - (const char*)first)) + ((const char*)last - (const char*)first);
}
#ifndef FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
// The two-iterator STLport signature, with its body: a declaration alone would win the overload for (float*, float*, float*) -- vector<float>::reserve
// 0x00724E30 expands that copy -- and leave a call of a function that nobody defines.
template<class I, class O> inline O FABLE_FASTCALL __uninitialized_copy(I first, I last, O result, const __true_type&)
{
    return (O)__copy_trivial(first, last, result);
}
#endif
template<> inline float* FABLE_FASTCALL __uninitialized_copy<const float*, float*>(const float* first, const float* last, float* result, const __true_type&)
{
    return (float*)__copy_trivial_float_range(first, last, result);
}
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_FLOAT_COPY_CALLED (opt-in, row 0x00678760) noinline -- CReactionMatch_Sphere 0x0067C2F0 calls 0x00477428. Without it VC7.1
// expands the size body into CArray<float>(const CArray<float>&) (95 bytes; Fable.exe 0x0067BCA0: 19 bytes, a call): no reader reports it, look at that copy.
template<> inline
#if defined(FABLE_RETAIL_STLP_VECTOR_FLOAT_COPY_CALLED) && defined(_MSC_VER)
__declspec(noinline)
#endif
vector<float>::vector(const vector<float>& x) : _Vector_base<float, allocator<float> >(x.size(), x.get_allocator())
{
    const float* const last = x._M_finish;
    const float* const first = x._M_start;
    float* const result = this->_M_start;
    this->_M_finish = __uninitialized_copy<const float*, float*>(first, last, result, __true_type());
}
#ifdef FABLE_RETAIL_STLP_VECTOR_FLOAT_FILL_SIZE_BODY
// Per-TU opt-in (row 0x00678760, through COpinionSet() 0x004538EB): vector<float>(n, x, a) 0x004516E7, size code that calls 0x00450E3A and fill_n
// 0x0043E060 (__fastcall: FABLE_RETAIL_STLP_FILL_N_FASTCALL). Same STLport text; off by default.
// Inline-budget: noinline -- 0x004538EB calls it, as FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE does for the plain template.
template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
vector<float>::vector(size_type n, const float& x, const allocator<float>& a) : _Vector_base<float, allocator<float> >(n, a)
{
    float* const first = this->_M_start;
    this->_M_finish = fill_n(first, n, x);
}
#endif
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
