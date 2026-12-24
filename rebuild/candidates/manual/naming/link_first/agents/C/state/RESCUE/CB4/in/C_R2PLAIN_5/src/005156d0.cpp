// std::vector<unsigned long>::clear() -- erase(begin(), end()) with STLport's __copy_trivial inlined
// Leaf: ?clear@?$vector@KV?$allocator@K@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005156D0, length 41 bytes.
// The caller is
// CPersistContext::Transfer<signed char> @ 0x005E9840 on its second argument. The body is
// `finish = __copy_trivial(end(), end(), begin())`: the `(last == first) ? result : memmove(...) + n`
// form keeps the never-true `cmp eax,eax` test and the zero-length `memmove` + `add` tail that VC7.1
// cannot fold through the by-value pointer temporaries.
// STLport __copy_trivial: byte block move, returns the advanced destination.
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00616C30 of the same function)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)   // the out-of-line copy 0x0046496F is compiled for size, with a frame
#endif
namespace std {
template<> inline unsigned long* vector<unsigned long>::erase(iterator first, iterator last)
{
    iterator result = __copy_ptrs(last, this->_M_finish, first, _IsPODType());
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
template void std::vector<unsigned long, std::allocator<unsigned long> >::clear();
