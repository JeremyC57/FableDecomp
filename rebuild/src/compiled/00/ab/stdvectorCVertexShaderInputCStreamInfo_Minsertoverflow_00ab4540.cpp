// std::vector<CVertexShaderInput::CStreamInfo>::_M_insert_overflow(position, x, __false_type, fill_len, atend) -- STLport 4.6: grow the block, copy the two halves around the new elements
// Leaf: ?_M_insert_overflow@?$vector@VCStreamInfo@CVertexShaderInput@@V?$allocator@VCStreamInfo@CVertexShaderInput@@@std@@@std@@IAEXPAVCStreamInfo@CVertexShaderInput@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4540, 242 bytes.
// Callees: __uninitialized_copy 0x00AB4450, __destroy_aux 0x00A5E900, malloc 0x00BFEA0E, free 0x00BFEA14.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo TInfo;
template void std::vector<TInfo>::_M_insert_overflow(TInfo*, const TInfo&, const std::__false_type&, size_t, bool);
