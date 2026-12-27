// CEnginePrimitiveManagerParticleMeshGroup::CEnginePrimitiveManagerParticleMeshGroup(CArray<CEngineScene*>& scenes) -- constructs the particle mesh group manager: sizes the point-light vertex shader table to five and looks up the mesh-group vertex and pixel shaders by name
// Leaf: ??0CEnginePrimitiveManagerParticleMeshGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC34D0, length 1520 bytes (`ret 4`, no EH frame). Vtable 0x012A63B8.
// Callees: CEnginePrimitiveManagerMeshBase ctor @ 0x00BEBC30, CVertexShader() @ 0x00A62FB0, CPixelShader() @ 0x00A5EC00,
//   vector<CVertexShader>::resize @ 0x00B6CBD0, CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0, GetVertexShader @ 0x00A5D5F0 /
//   GetPixelShader @ 0x00A5D720.
// Layout: engine/CEnginePrimitiveManagerParticleMeshGroup.h has the PDB 16-byte CArray at +0x20; retail's STLport vector is 12 bytes,
//   so every later member sits 4 lower (VertexShaderDisplacement +0x2c ... PixelShaderDisplacement +0x54), restated locally.
// Shape: as the landed line-group constructor 0x00BC4D90 (signed-index `*(begin() + index)` element access, real _Vector_base).
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); the vertex shader resources are
// CEngineResourceManager::VShaderResources[bank] (retail +0x29C0 + 8*bank, FableWin.pdb inline GetVShaderResource) and the pixel one
// ShaderResourcePixel (+0x2A98, GetPShaderResource). Shader classes from the shared headers (CShaderResource::GetVertexShader /
// GetPixelShader const, Ego_r.pdb / FableWin.pdb); were a local CEngineData / g_pEngineData stand-in and local shader models.
// Name fix (NF189, 2026-11-20, q4566): the row-local CVertexShaderArray / _Vector_base / allocator stand-ins are replaced by the
// shared STLport vector<CVertexShader> (stlport/fable_containers.h); its one-argument resize 0x00B6CBD0 is declared only
// (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL), as the stand-in's was.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE        // CPixelShader / CVertexShader: slot 1 is CShaderBase's (Ego_r)
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_IMPLICIT_DTOR   // 0x00BC3C20 goes straight to ~CEnginePrimitiveManagerOcclusionBase 0x00B38590
#include "engine/CEnginePrimitiveManagerMeshBase.h"   // the base chain: MeshBase 0x00BEBC30 : OcclusionBase : CEnginePrimitiveManager
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
struct CBase {
    virtual void VSlot0();
    CBase();                                       // 0x0099A2F0
};
struct IDirect3DVertexBuffer9;
class CVertexCompressionParams { public:
    float PosScaleX, PosScaleY, PosScaleZ, PosScaleW;
    float PosBiasX, PosBiasY, PosBiasZ, PosBiasW;
    CVertexCompressionParams()
        : PosScaleX(1.0f), PosScaleY(1.0f), PosScaleZ(1.0f), PosScaleW(1.0f),
          PosBiasX(0.0f), PosBiasY(0.0f), PosBiasZ(0.0f), PosBiasW(0.0f) { }
};
struct CVertexBufferBase : CBase {                 // 0x34 bytes
    IDirect3DVertexBuffer9*  PVertexBuffer;        // +0x04
    unsigned long            Length;               // +0x08
    long                     Type;                 // +0x0c
    unsigned char            Stride;               // +0x10
    CVertexCompressionParams CompressionParams;    // +0x14
    CVertexBufferBase() : Length(0), Type(0), CompressionParams() { }
};
class CVertexBufferWin32 : public CVertexBufferBase { public:    // vtable 0x0129BA20
    virtual void VSlot1();
    CVertexBufferWin32()
    {
        PVertexBuffer = 0;
        Stride = 0;
    }
};
class CIndexBuffer { public:                              // 0x14 bytes
    void* _vtable;
    unsigned char _body[0x10];
    CIndexBuffer();                                // 0x00AC1EC0
};
struct CEngineParticleConstantBlock { unsigned char _body[0x10]; };

class CEnginePrimitiveManagerParticleMeshGroup : public CEnginePrimitiveManagerMeshBase { public:   // vtable 0x012A63B8
    std::vector<CVertexShader> VertexShadersMeshPointLights;   // +0x20
    CVertexShader      VertexShaderDisplacement;   // +0x2c
    CPixelShader       PixelShader;                // +0x34
    CPixelShader       PixelShaderStipple;         // +0x3c
    CPixelShader       PixelShaderAdditiveAlpha;   // +0x44
    CPixelShader       PixelShaderAdditiveAlphaStipple;   // +0x4c
    CPixelShader       PixelShaderDisplacement;    // +0x54
    CEngineParticleConstantBlock ConstantBlock[40];    // +0x5c
    CEnginePrimitiveManagerParticleMeshGroup(CArray<CEngineScene*>& scenes);
    // The destructor is the compiler's own (compgen=1 in both PDBs): 0x00BC3C20 stores no table of this class; slot 0 is 0x00BC3C00.
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);                      // slot 1  0x00BC3410
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;                                         // slot 2  0x00BC3390
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase& sub, ERenderPassType pass);                           // slot 5  0x00BC25F0
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& prim, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);   // slot 7  0x00BC2470
};

CEnginePrimitiveManagerParticleMeshGroup::CEnginePrimitiveManagerParticleMeshGroup(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManagerMeshBase(scenes)
{
    VertexShadersMeshPointLights.resize(5);
    VertexShadersMeshPointLights[0] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)23)->GetVertexShader("VSHADER_MESH_GROUP_DIRLIGHT_FOG");
    VertexShadersMeshPointLights[1] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)23)->GetVertexShader("VSHADER_MESH_GROUP_DIRLIGHT_3POINTLIGHTS_FOG");
    VertexShadersMeshPointLights[2] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)23)->GetVertexShader("VSHADER_MESH_GROUP_DIRLIGHT_3POINTLIGHTS_FOG");
    VertexShadersMeshPointLights[3] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)23)->GetVertexShader("VSHADER_MESH_GROUP_DIRLIGHT_3POINTLIGHTS_FOG");
    VertexShadersMeshPointLights[4] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)23)->GetVertexShader("VSHADER_MESH_GROUP_DIRLIGHT_5POINTLIGHTS_FOG");
    VertexShaderDisplacement = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)23)->GetVertexShader("VSHADER_MESH_GROUP_DISPLACEMENT");
    PixelShader = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_MESH_GROUP");
    PixelShaderStipple = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_MESH_GROUP_STIPPLE");
    PixelShaderAdditiveAlpha = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_MESH_GROUP_ADDITIVE_ALPHA");
    PixelShaderAdditiveAlphaStipple = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_MESH_GROUP_ADDITIVE_ALPHA_STIPPLE");
    PixelShaderDisplacement = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_MESH_GROUP_DISPLACEMENT");
}