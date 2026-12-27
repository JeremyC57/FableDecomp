// CVertexShader::~CVertexShader() -- release the counted vertex-shader data at +4 (count at +0x10, deleted through its virtual deleting destructor), then the inline CShaderBase destructor
// Leaf: ??1CVertexShader@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BE1E0, length 35 bytes.
// Catalog label "CPhysicsMeshInfo::~CPhysicsMeshInfo" is propagated: the vtables stored here are
// CVertexShader (0x0129B3D0) and its base CShaderBase (0x0129A030) per rtti-vtables.tsv.
// Callees: the data object's virtual `scalar deleting destructor` (vtable slot 0, `push 1 ; call [eax]`).
// Shape: the CPixelShader twin (0x00987E20): own vtable store, the data pointer read once into a
// local for the null test, `dec [ecx+10h] ; jne`, the virtual delete, then the base's inline
// destructor stores its vtable. The vertex-shader data keeps its count at +0x10 (declaration and
// two more words before it).
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_DATA
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#include "fable_compiler.h"
#include "engine/CVertexShader.h"

#pragma inline_depth(0)
namespace {
void DestroyOne(CVertexShader* shader)   // Fidelity: scaffolding, not retail; unused: a call of the destructor, so that the compiler writes it out of line
{
    shader->CVertexShader::~CVertexShader();
}
}
#pragma inline_depth()
