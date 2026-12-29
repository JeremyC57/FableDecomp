// std::vector<CEngineTextureMorph>::operator=(const vector& x) -- STLport assignment: if x is not *this, grow into a fresh block (malloc, copy-construct, then _M_clear the old one) when x is larger than the capacity, else assign over the live elements and destroy the surplus or copy-construct the tail; size becomes x.size()
// Leaf: ??4?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00728830, 311 bytes, thiscall, returns *this, `ret 4`.
// Identity (proven): bound (reloc_bindings) ??4?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAEAAV01@ABV01@@Z, also in Ego_r.pdb; its __uninitialized_copy and _M_clear are bound to CEngineTextureMorph (as stand-ins with one template argument / a struct allocator); the element is 20 bytes; callers include CTCLook::OnAppearanceDraw 0x007542B0 and the landed copy/fill helpers.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy<const T*, T*>(first, last, result, const __false_type&) 0x005BBC93,
//   vector::_M_clear() 0x006CB340 (thiscall), __copy<const T*, T*, int>(first, last, result,
//   const random_access_iterator_tag&, int*) 0x00728680 and _Destroy<T*>(first, last) 0x005BC0C6 (__fastcall, out of line).
// Shape (family L032): STLport 4.6 vector.c operator= verbatim (element count by the 20-byte magic divide); the empty
//   tags are homed on the x argument slot, which VC7.1 does only when it sees the bodies of __copy and __uninitialized_copy
//   (the shared STLport text, called out of line).
// CompilerFlags: /Gr
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33         // CEngineTextureMorph's copy constructor 0x005BB9FA is called
#define FABLE_RETAIL_ENGINE_MORPH_COPY_SIZE_PASS33                // __uninitialized_copy<const CEngineTextureMorph*, ..> 0x005BBC93: size body
#include "rebuild_abi.h"
#define FABLE_RETAIL_ENGINE_MORPH_ALLOCATE_SIZE_PASS33            // allocator<CEngineTextureMorph>::allocate 0x005B9DE7: size body
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureMorph.h"

namespace std {
template<> void vector<CEngineTextureMorph>::_M_clear();                                                     // 0x006CB340, called
template<> void FABLE_FASTCALL _Destroy(CEngineTextureMorph* first, CEngineTextureMorph* last);              // 0x005BC0C6, called
#ifdef _MSC_VER
#pragma optimize("s", on)      // 0x005BAF28 is compiled for size in Fable.exe; the text is STLport's
#endif
// Inline-budget: __declspec(noinline) -- vector<CCompositeBlendDesc>::operator= 0x006CADE0 calls it at 0x006CAE37 and 0x006CAEC5; without it VC7.1 expands
//   the helper there and the copy of 0x006CADE0 is different at 0xC.
template<>
inline
#ifdef _MSC_VER
__declspec(noinline)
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

template std::vector<CEngineTextureMorph>& std::vector<CEngineTextureMorph>::operator=(const std::vector<CEngineTextureMorph>&);
