// std::vector<CEngineTextureDecal>::operator=(const vector& x) -- STLport vector assignment of engine texture decals: reallocate and copy when x exceeds the capacity, else assign over the live elements and destroy the surplus or copy-construct the tail
// Leaf: ??4?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077B860, 311 bytes (thiscall, `ret 4`, returns this).
// Identity: the 20-byte element (`imul 66666667h ; sar edx,3`) is the retail CEngineTextureDecal {OriginalTextureIndex, DecalID, vector<CCompositeBlendDesc>
//   OverlaidBlends}: the old block goes through vector<CEngineTextureDecal>::_M_clear 0x0070B1C0 (the callee of _M_insert_overflow 0x0070B240), and the element
//   helpers copy two words plus a vector of 16-byte CCompositeBlendDesc. Caller: NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh 0x0077B350.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy<const T*, T*> 0x0077B700 (twice), _M_clear 0x0070B1C0,
//   __copy(first, last, result, random_access_iterator_tag, int*) 0x0077B7A0 (twice), _Destroy(first, last) 0x00709940.
// Shape: STLport vector.c operator= from the shared header, the twin of 0x00728830. The empty tags are homed on the dead x argument slot, which VC7.1 does only
//   when it sees the bodies of __copy and __uninitialized_copy (called out of line).
// CompilerFlags: /Gr
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346 and its callees are size code
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#include <new>
#include "engine/CEngineTextureDecal_STLHelpers.h"
namespace std {
template<> void vector<CEngineTextureDecal>::_M_clear();                                          // 0x0070B1C0, called
template<> void FABLE_FASTCALL _Destroy(CEngineTextureDecal* first, CEngineTextureDecal* last);   // 0x00709940, called
}
template std::vector<CEngineTextureDecal>& std::vector<CEngineTextureDecal>::operator=(const std::vector<CEngineTextureDecal>&);
