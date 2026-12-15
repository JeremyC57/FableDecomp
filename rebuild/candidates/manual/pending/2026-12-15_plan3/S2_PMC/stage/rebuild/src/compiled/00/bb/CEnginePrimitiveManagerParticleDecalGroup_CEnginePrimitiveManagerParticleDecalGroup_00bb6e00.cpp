// CEnginePrimitiveManagerParticleDecalGroup::CEnginePrimitiveManagerParticleDecalGroup(CArray<CEngineScene*>& scenes) -- constructs the particle decal group manager: shader / vertex buffer / index buffer members, registers EnableGroupDecals, fills the point-light shader index table and looks up its landscape / mesh decal vertex and pixel shaders by name
// Leaf: ??0CEnginePrimitiveManagerParticleDecalGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Name fix (PLAN3 S2_PMC, Ego_r.pdb / FableWin.pdb): this constructor and its base constructor CEnginePrimitiveManager 0x00BACDB0 take the scene list as
//   `CArray<CEngineScene*>&` (both PDB sets for both); the row passed a stand-in pointer of the same width, so the bytes are unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB6E00, length 1841 bytes (`ret 4`, no EH frame).
// Callees: CEnginePrimitiveManager ctor @ 0x00BACDB0, CVertexShader() @ 0x00A62FB0 (eh-free array loops), CPixelShader() @ 0x00A5EC00,
//   CBaseClassNonCopyable() @ 0x0099A2F0, CIndexBuffer() @ 0x00AC1EC0, RegisterEnable @ 0x00BACD80, CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0,
//   CShaderResource::GetVertexShader @ 0x00A5D5F0 / GetPixelShader @ 0x00A5D720. Vtable 0x012A5998.
// Layout: engine/CEnginePrimitiveManagerParticleDecalGroup.h offsets hold (0x124 bytes) but its members are opaque byte arrays;
//   the class is restated locally with the real shader / buffer types (models as the landed 0x00BABB50 / 0x00BAD040).
// Shape: the decal vertex resource (+0x29C0) is read once into a named local ahead of the first name temporary (retail edi);
//   the occlusion vertex (+0x2A60) and pixel (+0x2A98) resources go through inline getters so each is loaded right before the pushes.
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); the vertex shader resources are
// CEngineResourceManager::VShaderResources[bank] (retail +0x29C0 + 8*bank, FableWin.pdb inline GetVShaderResource) and the pixel one
// ShaderResourcePixel (+0x2A98, GetPShaderResource). Shader classes from the shared headers (CShaderResource::GetVertexShader /
// GetPixelShader const, Ego_r.pdb / FableWin.pdb); were a local CEngineData / g_pEngineData stand-in and local shader models.
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#include "fable_string.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
struct CEngineSceneArray;
template <class T> class CArray;                  // engine/CArray.h (forward declaration only): the scene list the PDB constructors take
class CEngineScene;
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();   // 0x0099A300
    CBaseClassNonCopyable();                                       // 0x0099A2F0
};
struct IDirect3DVertexBuffer9;
class CVertexCompressionParams { public:
    float PosScaleX, PosScaleY, PosScaleZ, PosScaleW;
    float PosBiasX, PosBiasY, PosBiasZ, PosBiasW;
    CVertexCompressionParams()
        : PosScaleX(1.0f), PosScaleY(1.0f), PosScaleZ(1.0f), PosScaleW(1.0f),
          PosBiasX(0.0f), PosBiasY(0.0f), PosBiasZ(0.0f), PosBiasW(0.0f) { }
};
struct CVertexBufferBase : CBaseClassNonCopyable {                 // 0x34 bytes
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
class CEnginePrimitiveManager { public:                   // 0x0c bytes
    virtual ~CEnginePrimitiveManager();
    unsigned char _body[0x8];
    CEnginePrimitiveManager(CArray<CEngineScene*>& scenes);   // 0x00BACDB0
    void AddEnableConsoleVariable(const CCharString& name);  // 0x00BACD80
};

class CEnginePrimitiveManagerParticleDecalGroup : public CEnginePrimitiveManager { public:   // vtable 0x012A5998, 0x124 bytes
    unsigned long      PointLightShaderIndex[6];                // +0x0c
    CVertexShader      LandscapeDecalVertexShader[3];           // +0x24
    CVertexShader      MeshDecalVertexShader[3];                // +0x3c
    CVertexShader      MeshDecalTwoPassStencilVertexShader;     // +0x54
    CVertexShader      MeshDecalOnePassStencilVertexShader;     // +0x5c
    CVertexShader      MeshDecalStencilClearVertexShader;       // +0x64
    CPixelShader       LandscapeDecalPixelShader;               // +0x6c
    CPixelShader       MeshDecalPixelShader;                    // +0x74
    CPixelShader       MeshDecalTwoPassStencilPixelShader;      // +0x7c
    CPixelShader       MeshDecalOnePassStencilPixelShader;      // +0x84
    CPixelShader       MeshDecalStencilClearPixelShader;        // +0x8c
    CVertexBufferWin32 LandscapeDecalVertexBuffer;              // +0x94
    CIndexBuffer       LandscapeDecalIndexBuffer;               // +0xc8
    CVertexBufferWin32 MeshDecalVertexBuffer;                   // +0xdc
    CIndexBuffer       MeshDecalIndexBuffer;                    // +0x110
    CEnginePrimitiveManagerParticleDecalGroup(CArray<CEngineScene*>& scenes);
    virtual ~CEnginePrimitiveManagerParticleDecalGroup();
};

CEnginePrimitiveManagerParticleDecalGroup::CEnginePrimitiveManagerParticleDecalGroup(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    AddEnableConsoleVariable("EnableGroupDecals");
    PointLightShaderIndex[0] = 0;
    PointLightShaderIndex[1] = 1;
    PointLightShaderIndex[2] = 1;
    PointLightShaderIndex[3] = 1;
    PointLightShaderIndex[4] = 2;
    PointLightShaderIndex[5] = 2;
    const CShaderResource* vertexResource = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)0);
    LandscapeDecalVertexShader[0] = vertexResource->GetVertexShader("VSHADER_LANDSCAPE_DECAL_DIRLIGHT");
    LandscapeDecalVertexShader[1] = vertexResource->GetVertexShader("VSHADER_LANDSCAPE_DECAL_DIRLIGHT_3POINTLIGHTS");
    LandscapeDecalVertexShader[2] = vertexResource->GetVertexShader("VSHADER_LANDSCAPE_DECAL_DIRLIGHT_5POINTLIGHTS");
    MeshDecalVertexShader[0] = vertexResource->GetVertexShader("VSHADER_MESH_DECAL_DIRLIGHT");
    MeshDecalVertexShader[1] = vertexResource->GetVertexShader("VSHADER_MESH_DECAL_DIRLIGHT_3POINTLIGHTS");
    MeshDecalVertexShader[2] = vertexResource->GetVertexShader("VSHADER_MESH_DECAL_DIRLIGHT_5POINTLIGHTS");
    MeshDecalTwoPassStencilVertexShader = vertexResource->GetVertexShader("VSHADER_MESH_DECAL_STENCIL_TWO_PASS");
    MeshDecalStencilClearVertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)20)->GetVertexShader("VSHADER_OCCLUSION_BOX");
    LandscapeDecalPixelShader = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_DECAL");
    MeshDecalPixelShader = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_DECAL");
    MeshDecalTwoPassStencilPixelShader = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_DECAL_STENCIL_TWO_PASS");
    MeshDecalStencilClearPixelShader = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_DECAL_STENCIL_TWO_PASS");
}