// CVertexShaderInput::AddStream(unsigned long, const CVertexStreamFormat&, bool) -- append a stream with its number and format; then the Direct3D declaration, when it is wanted
// Leaf: ?AddStream@CVertexShaderInput@@QAEXKABVCVertexStreamFormat@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB3B40, 1135 bytes.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_N3DPRIMITIVE_INPUTS_ONE
#include "engine/CVertexShaderInput.h"
void CVertexShaderInput::AddStream(unsigned long stream_index, const CVertexStreamFormat& format, bool generate_declaration)
{
    DataStreams.push_back(CStreamInfo(stream_index, format));
    if (generate_declaration)
        GenerateD3DDeclaration();
}
