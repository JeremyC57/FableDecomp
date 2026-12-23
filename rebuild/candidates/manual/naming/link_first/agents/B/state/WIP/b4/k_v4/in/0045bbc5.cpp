// std::vector<CRGBColour>::_M_allocate_and_copy(size_type n, const CRGBColour* first, const CRGBColour* last) -- STLport 4.6 _vector.h: allocate n elements (none for zero) and copy-construct [first, last) into them; returns the block
// Leaf: ??$_M_allocate_and_copy@PBVCRGBColour@@@?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@IAEPAVCRGBColour@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045BBC5, length 68 bytes, `ret 0Ch` (thiscall: n, first, last).
// Identity (proven): its one caller is the operator= of the same vector, 0x0045BAAA, which binds this name.
// Callees: malloc 0x00BFEA0E (not called for n == 0); std::_Construct<CRGBColour, CRGBColour> 0x0045BB8F, out of line.
// Form: explicit instantiation of the protected member template of stlport/fable_containers.h on the element of engine/CRGBColour.h; it had a vector of its own.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
template CRGBColour* std::vector<CRGBColour>::_M_allocate_and_copy<const CRGBColour*>(unsigned int, const CRGBColour*, const CRGBColour*);
