// CShaderResource::~CShaderResource() -- close the shader bank, forget the render manager; then the vertex shader input and the shaders
// Leaf: ??1CShaderResource@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5D800, 108 bytes.
// Callees: CloseShaderBank 0x00A5D580, free 0x00BFEA14, __destroy_aux 0x00A5E900, ~CBaseClass 0x0099A2E0, ~CBaseClassNonCopyable 0x0099A300.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CSHADERRESOURCE_LAYOUT_ONE
#define FABLE_RETAIL_CSHADERRESOURCE_BASE_ONE
#include "engine/CShaderResource.h"
CShaderResource::~CShaderResource()
{
    CloseShaderBank();
    ShaderRenderManager = 0;
}
