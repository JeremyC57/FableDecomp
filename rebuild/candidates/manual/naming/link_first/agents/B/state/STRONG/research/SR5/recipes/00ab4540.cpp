// Leaf: ?_M_insert_overflow@?$vector@VCStreamInfo@CVertexShaderInput@@V?$allocator@VCStreamInfo@CVertexShaderInput@@@std@@@std@@IAEXPAVCStreamInfo@CVertexShaderInput@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /Gr
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_compiler.h"
#include "engine/CVertexShaderInput.h"

template void std::vector<CVertexShaderInput::CStreamInfo>::_M_insert_overflow(CVertexShaderInput::CStreamInfo*,
    const CVertexShaderInput::CStreamInfo&, const std::__false_type&, unsigned int, bool);
