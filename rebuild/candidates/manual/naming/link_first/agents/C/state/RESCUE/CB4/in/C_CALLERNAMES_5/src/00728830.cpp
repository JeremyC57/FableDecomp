// std::vector<CEngineTextureMorph>::operator=(const vector& x) -- STLport assignment: if x is not *this, grow into a fresh block (malloc, copy-construct, then _M_clear the old one) when x is larger than the capacity, else assign over the live elements and destroy the surplus or copy-construct the tail; size becomes x.size()
// Retail: Fable.exe (TLC, VC7.1) @ 0x00728830, 311 bytes, thiscall, returns *this, `ret 4`.
// Identity (proven): bound (reloc_bindings) ??4?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAEAAV01@ABV01@@Z, also in Ego_r.pdb; its __uninitialized_copy and _M_clear are bound to CEngineTextureMorph (as stand-ins with one template argument / a struct allocator); the element is 20 bytes; callers include CTCLook::OnAppearanceDraw 0x007542B0 and the landed copy/fill helpers.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy<const T*, T*>(first, last, result, const __false_type&) 0x005BBC93,
//   vector::_M_clear() 0x006CB340 (thiscall), __copy<const T*, T*, int>(first, last, result,
//   const random_access_iterator_tag&, int*) 0x00728680 and _Destroy<T*>(first, last) 0x005BC0C6 (__fastcall, out of line).
// Shape (family L032): STLport 4.6 vector.c operator= verbatim (element count by the 20-byte magic divide); the empty
//   tags are homed on the x argument slot, which VC7.1 does only when __copy and __uninitialized_copy have same-TU
//   noinline bodies (their real STLport bodies here; only operator= is graded).
// Leaf: ??4?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAEAAV01@ABV01@@Z
// Port: the row-local STLport model is replaced by the shared headers. __copy 0x00728680 and the size-mode __uninitialized_copy 0x005BBC93 stay
//   visible and out of line, _M_clear, the range _Destroy and vector<CCompositeBlendDesc>::operator= 0x006CADE0 are declared only.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_DESTROY_RANGE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33
#define FABLE_RETAIL_ENGINE_MORPH_COPY_SIZE_PASS33
#define FABLE_RETAIL_ENGINE_MORPH_ALLOCATE_SIZE_PASS33
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CCompositeBlendDesc.h"
extern template std::vector<CCompositeBlendDesc>& std::vector<CCompositeBlendDesc>::operator=(const std::vector<CCompositeBlendDesc>&);   // 0x006CADE0
#include "engine/CEngineTextureMorph.h"
template std::vector<CEngineTextureMorph>& std::vector<CEngineTextureMorph>::operator=(const std::vector<CEngineTextureMorph>&);
