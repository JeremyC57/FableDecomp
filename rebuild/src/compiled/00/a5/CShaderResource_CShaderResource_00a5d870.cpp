// CShaderResource::CShaderResource() -- the base class, no shader bank, no shaders, the vertex shader input, no declaration, vertex format 0, no render manager
// Leaf: ??0CShaderResource@@AAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5D870, 51 bytes.
// Name and access: Ego_r.pdb, Ego_d.pdb and FableWin.pdb, all private; CShaderRenderManager is a friend and CreateResource 0x0098B860 the only caller.
// Callees: CBaseClassNonCopyable 0x0099A2F0, CVertexShaderInput 0x00AB3B10. The class table 0x0129D580 names the deleting destructor 0x00A5EBE0, a thin row on this unit.
// Shape: Fable.exe clears ShaderRenderManager last, after the members behind it: an assignment in the body.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL   // 0x00A5E900, called by the copy of ~CVertexShaderInput 0x00A5EB70
#define FABLE_RETAIL_CSHADERRESOURCE_LAYOUT_ONE
#define FABLE_RETAIL_CSHADERRESOURCE_BASE_ONE
#include "engine/CShaderResource.h"
CShaderResource::CShaderResource()
    : ShaderBank(0), VertexShaderDeclaration(0), VertexFormat((EVertexType)0)
{
    ShaderRenderManager = 0;
}
