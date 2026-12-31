// std::vector<CVertexShaderInput::CStreamInfo>::push_back(const CStreamInfo&) -- copy-construct the stream description at the end, or grow
// Leaf: ?push_back@?$vector@VCStreamInfo@CVertexShaderInput@@V?$allocator@VCStreamInfo@CVertexShaderInput@@@std@@@std@@QAEXABVCStreamInfo@CVertexShaderInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4640, 76 bytes.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_N3DPRIMITIVE_INPUTS_ONE
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo TInfo;
extern template void std::vector<TInfo>::_M_insert_overflow(TInfo*, const TInfo&, const std::__false_type&, size_t, bool);   // 0x00AB4540, called
template void std::vector<TInfo>::push_back(const TInfo&);
