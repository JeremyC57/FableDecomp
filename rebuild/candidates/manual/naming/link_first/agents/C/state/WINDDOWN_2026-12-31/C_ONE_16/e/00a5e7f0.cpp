// std::__uninitialized_copy(first, last, result, __false_type) for CVertexShaderInput::CStreamInfo -- STLport 4.6: copy-construct the 20-byte elements
// Leaf: ??$__uninitialized_copy@PBVCStreamInfo@CVertexShaderInput@@PAV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5E7F0, 260 bytes.
// Caller: vector::operator= 0x00A5E9C0.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo TInfo;
template TInfo* __fastcall std::__uninitialized_copy<const TInfo*, TInfo*>(const TInfo*, const TInfo*, TInfo*, const std::__false_type&);
