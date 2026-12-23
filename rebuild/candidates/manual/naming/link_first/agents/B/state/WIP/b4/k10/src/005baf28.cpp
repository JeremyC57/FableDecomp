// std::__uninitialized_copy for const CCompositeBlendDesc -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PBVCCompositeBlendDesc@@PAV1@@std@@YIPAVCCompositeBlendDesc@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BAF28, length 43 bytes, `ret 8`:
//   push ebx ; push esi ; mov ebx,edx ; mov esi,ecx ; cmp esi,ebx ; push edi ; mov edi,[esp+10h] ; je E ;
//   L: test edi,edi ; je S ; push esi ; mov ecx,edi ; call CCompositeBlendDesc::CCompositeBlendDesc(const&) 0x005BA48A ;
//   S: add esi,16 ; add edi,16 ; cmp esi,ebx ; jne L ; E: mov eax,edi ; pop edi ; pop esi ; pop ebx ; ret 8
// Identity (FINDINGS chunk 387; was the descriptive batch row UninitCopy_CCompositeBlendDesc_005baf28 with a by-value
//   allocator argument): its callers are the STLport `(const_pointer)__x._M_start` copies of vector<CCompositeBlendDesc>
//   -- the copy constructor 0x005BB346 (0x005BB36D), operator= 0x006CADE0 (0x006CAE37, 0x006CAEC5) and
//   _M_allocate_and_copy 0x006CAD30 (0x006CAD59) -- plus the inline copies of records that own such a vector
//   (__uninitialized_copy<CEngineTextureMorph*> 0x006CB0D0, __uninitialized_fill_n<CEngineTextureMorph*> 0x006CB170,
//   the decal / body-part-mesh helpers 0x0070AA50, 0x0070AAF0, 0x00BEE6DC, ...); the mutable-pointer instantiation is
//   the separate body 0x006CAC20 (no identical-code folding in retail). The callee is the landed
//   CCompositeBlendDesc::CCompositeBlendDesc(const CCompositeBlendDesc&) (Ego_r.pdb ??0CCompositeBlendDesc@@QAE@ABV0@@Z).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CCompositeBlendDesc.h"
template CCompositeBlendDesc* __fastcall std::__uninitialized_copy<const CCompositeBlendDesc*, CCompositeBlendDesc*>(const CCompositeBlendDesc*, const CCompositeBlendDesc*, CCompositeBlendDesc*, const std::__false_type&);
