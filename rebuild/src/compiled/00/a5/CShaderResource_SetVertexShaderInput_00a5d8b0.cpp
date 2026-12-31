// Leaf: ?SetVertexShaderInput@CShaderResource@@QAEXABVCVertexShaderInput@@@Z
// CShaderResource::SetVertexShaderInput(const CVertexShaderInput& input) -- assigns both arrays of the vertex-shader input (out-of-line CArray assignments) and points the declaration at the element array's data
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5D8B0, length 66 bytes.
// Shape: the implicit CVertexShaderInput::operator= inlined (the vptr is not copied: +4 and +0x10 of the input),
// Callees: std::vector<CVertexShaderInput::CStreamInfo>::operator= 0x00A5E9C0, std::vector<_D3DVERTEXELEMENT9>::operator= 0x00A5E2E0.
// PeekD3DDeclaration (FableWin.exe calls it here) is expanded: the first element, or the array itself when it is empty.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKD3DDECLARATION_ONE
#define FABLE_RETAIL_CSHADERRESOURCE_LAYOUT_ONE
#include "engine/CShaderResource.h"

void CShaderResource::SetVertexShaderInput(const CVertexShaderInput& input)
{
    VertexShaderInput = input;
    VertexShaderDeclaration = VertexShaderInput.PeekD3DDeclaration();
}
