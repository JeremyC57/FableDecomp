// std::__copy_ptrs for const CCompositeBlendDesc -- STLport 4.6: see below
// Leaf: ??$__copy_ptrs@PBVCCompositeBlendDesc@@PAV1@@std@@YIPAVCCompositeBlendDesc@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CAB60, 57 bytes, `__fastcall` (first ecx, last edx, result and the empty tag on the
//   stack), `ret 8`.
// Identity (proven): called (twice) only by the landed std::vector<CCompositeBlendDesc>::operator= 0x006CADE0 (Ego_r.pdb ??4?$vector@VCCompositeBlendDesc@@... bound there; the const source range); Ego_r.pdb CCompositeBlendDesc is {ulong TextureIndex, ECompositeBlendType BlendType, CRGBColour DiffuseColour, SpecularColour}, 16 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CCompositeBlendDesc.h"
template CCompositeBlendDesc* std::__copy_ptrs<const CCompositeBlendDesc*, CCompositeBlendDesc*>(const CCompositeBlendDesc*, const CCompositeBlendDesc*, CCompositeBlendDesc*, const std::__false_type&);
