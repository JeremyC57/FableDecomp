// CVertexShader::`scalar deleting destructor'(unsigned int) -- release the shared CVertexShaderData (delete at zero references), CShaderBase vtable restore, free on bit 0
// Leaf: ??_GCVertexShader@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C1AE0, length 55 bytes.
// Callees: operator delete @ 0x00BFE9BC; the data object's virtual destructor is called through slot 0 with
// the delete flag 1. Vtables: 0x0129B3D0 = CVertexShader (rtti-vtables.tsv, slot 0 is this function),
// 0x0129A030 = CShaderBase (the inline base destructor's store). The manifest calls it a
// `vector_deleting_destructor'; the `test byte ptr [esp+8],1` / `ret 4` body is the scalar one (??_G).
// Layout: the data object holds two more words before its count (+0x10).
// Shape: `~CVertexShader() { T* d = Data; if (d) { if (--d->m_refCount == 0) delete d; } }` -- the explicit
// null test, `dec dword ptr [ecx+10h] ; jne`, the plain `delete` without a second null test, then the
// CShaderBase vtable store and the `test byte ptr [esp+8],1` free. engine/CVertexShader.h gives the
// 8-byte {vptr, Data} layout; it is a flat record so the polymorphic model is local.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_DATA
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#include "fable_compiler.h"
#include "engine/CVertexShader.h"

namespace {
void DestroyOne(CVertexShader* shader) { shader->CVertexShader::~CVertexShader(); }   // Fidelity: scaffolding, not retail; the expanded destructor names the class table, so this unit writes it and ??_G
}
