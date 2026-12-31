// std::__uninitialized_copy(first, last, result, __false_type) for CVertexShaderInput::CStreamInfo -- STLport 4.6: copy-construct the 20-byte elements
// Leaf: ??$__uninitialized_copy@PAVCStreamInfo@CVertexShaderInput@@PAV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4450, 61 bytes.
// Caller: vector::_M_insert_overflow 0x00AB4540.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo TInfo;
template TInfo* __fastcall std::__uninitialized_copy<TInfo*, TInfo*>(TInfo*, TInfo*, TInfo*, const std::__false_type&);
