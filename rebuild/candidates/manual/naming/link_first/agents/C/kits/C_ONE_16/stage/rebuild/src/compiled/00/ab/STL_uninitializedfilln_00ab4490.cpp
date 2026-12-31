// std::__uninitialized_fill_n(CVertexShaderInput::CStreamInfo*, unsigned int, const CVertexShaderInput::CStreamInfo&, const __false_type&) -- copy-construct n stream descriptions
// Leaf: ??$__uninitialized_fill_n@PAVCStreamInfo@CVertexShaderInput@@IV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4490, 173 bytes.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_N3DPRIMITIVE_INPUTS_ONE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CVertexShaderInput.h"
template CVertexShaderInput::CStreamInfo* FABLE_FASTCALL std::__uninitialized_fill_n(CVertexShaderInput::CStreamInfo*, size_t, const CVertexShaderInput::CStreamInfo&, const std::__false_type&);
