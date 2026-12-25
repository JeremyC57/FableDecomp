// CVertexShaderData::CVertexShaderData(IDirect3DVertexDeclaration9* declaration, IDirect3DVertexShader9* shader, const _D3DVERTEXELEMENT9* format, const CCharString& name, const CCharString& constantLayout) -- keep the two Direct3D objects and the element list with one reference
// Leaf: ??0CVertexShaderData@@AAE@PAUIDirect3DVertexDeclaration9@@PAUIDirect3DVertexShader9@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@3@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A62FC0, 48 bytes.
// Name: Ego_r.pdb 0x00BCEDD0, FableWin.pdb. The landed row named the first two parameters the other way round (IUnknown* shader, IUnknown* declaration);
// Ego_r.pdb's members are VertexDeclaration +4, VertexShader +8, FormatDecl +0xC, ReferenceCount +0x10. The two names are not read.
// Class: engine/CVertexShader.h. Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0. Class table 0x0129DA50, slot 0 = 0x00A630D0.
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADERDATA
#define FABLE_RETAIL_CVERTEXSHADERDATA_CTOR_DECL
#define FABLE_RETAIL_CVERTEXSHADERDATA_DTOR_BODY
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#include "fable_compiler.h"
#include "engine/CVertexShader.h"

CVertexShaderData::CVertexShaderData(IDirect3DVertexDeclaration9* declaration, IDirect3DVertexShader9* shader, const _D3DVERTEXELEMENT9* format, const CCharString& name, const CCharString& constantLayout)
    : VertexDeclaration(declaration)
    , VertexShader(shader)
    , FormatDecl(const_cast<_D3DVERTEXELEMENT9*>(format))
    , ReferenceCount(1)
{
}
