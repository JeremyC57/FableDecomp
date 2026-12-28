// 006cade0 std::vector<CCompositeBlendDesc>::operator=
// CompilerFlags: /Gr
// Leaf: ??4?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEAAV01@ABV01@@Z
// Layout: 12-byte STLport vector of the 16-byte CCompositeBlendDesc (engine/CCompositeBlendDesc.h).
// Shape: STLport 4.6 _vector.c operator= of the shared header (was a private namespace FableAssign_006cade0).
//   Its callees are __uninitialized_copy 0x005BAF28 (a size body that calls the element's copy constructor 0x005BA48A)
//   and __copy_ptrs 0x006CAB60, both __fastcall.
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
#include "engine/CCompositeBlendDesc.h"
#include "fable_compiler.h"

namespace std {
#ifdef _MSC_VER
#pragma optimize("s", on)      // 0x005BAF28 is compiled for size in Fable.exe; the text is STLport's
#endif
// Inline-budget: __declspec(noinline) -- operator= calls it at 0x006CAE37 and 0x006CAEC5 while _M_allocate_and_copy is expanded.
template<>
#ifdef _MSC_VER
__declspec(noinline)
#else
inline
#endif
CCompositeBlendDesc* FABLE_FASTCALL
__uninitialized_copy(const CCompositeBlendDesc* first, const CCompositeBlendDesc* last, CCompositeBlendDesc* result, const __false_type&)
{
    CCompositeBlendDesc* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}

template std::vector<CCompositeBlendDesc>& std::vector<CCompositeBlendDesc>::operator=(const std::vector<CCompositeBlendDesc>&);
