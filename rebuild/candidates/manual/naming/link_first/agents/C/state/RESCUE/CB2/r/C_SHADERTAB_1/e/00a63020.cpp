// CVertexShader::CVertexShader(const CArray<unsigned long>& code, const _D3DVERTEXELEMENT9* declaration, const CCharString& name, const CCharString& constantLayout) -- create the D3D vertex shader and its declaration, then the shared data
// Leaf: ??0CVertexShader@@AAE@ABV?$CArray@K@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A63020, 167 bytes.
// Name: Ego_r.pdb 0x00BCEE30, FableWin.pdb. The constructor is private there; the landed row defined a class of its own (CVertexShaderConstructorView).
// Class tables written: CVertexShader 0x0129B3D0, CShaderBase 0x0129A030, CVertexShaderData 0x0129DA50, all through engine/CVertexShader.h.
// Callees: GFGetSystemManager 0x009A4EC0 (PDisplayManager +0x60, D3DDevice +0x58), IDirect3DDevice9::CreateVertexShader (slot 91) and
// CreateVertexDeclaration (slot 86), operator new 0x00BFEA1A, CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Unit: both PDBs have the constructor of CVertexShaderData 0x00A62FC0 in the same object file (lib_vertex_shader.obj), directly in front, so both stand here.
// The name and the constant layout reach only the constructor of CVertexShaderData, which does not use them.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADERDATA
#define FABLE_RETAIL_CVERTEXSHADERDATA_CTOR_DECL
#define FABLE_RETAIL_CVERTEXSHADERDATA_DTOR_BODY
#define FABLE_RETAIL_CVERTEXSHADER_CREATE_CTOR
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_DATA
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CVertexShader.h"

struct CShaderDisplayView { unsigned char BeforeDevice[0x58]; IDirect3DDevice9* D3DDevice; };
class CSystemManager { public: unsigned char BeforeDisplay[0x60]; CShaderDisplayView* PDisplayManager; };
CSystemManager* __fastcall GFGetSystemManager(); // 0x009A4EC0

CVertexShaderData::CVertexShaderData(IDirect3DVertexDeclaration9* declaration, IDirect3DVertexShader9* shader, const _D3DVERTEXELEMENT9* format, const CCharString& name, const CCharString& constantLayout)
    : VertexDeclaration(declaration)
    , VertexShader(shader)
    , FormatDecl(const_cast<_D3DVERTEXELEMENT9*>(format))
    , ReferenceCount(1)
{
}   // 0x00A62FC0; in front of the constructor below as in Fable.exe, which expands it at 0x00A63020

CVertexShader::CVertexShader(const CArray<unsigned long>& code, const _D3DVERTEXELEMENT9* declaration, const CCharString& name, const CCharString& constantLayout)
{
    IDirect3DDevice9* device = GFGetSystemManager()->PDisplayManager->D3DDevice;
    IDirect3DVertexShader9* shader;
    device->CreateVertexShader(code.GetAsCArray(), &shader);
    IDirect3DVertexDeclaration9* vertexDeclaration;
    device->CreateVertexDeclaration(declaration, &vertexDeclaration);
    Data = new CVertexShaderData(vertexDeclaration, shader, declaration, name, constantLayout);
}
