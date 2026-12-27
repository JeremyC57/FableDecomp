// CEnginePrimitiveManagerParticleLineGroup::CEnginePrimitiveManagerParticleLineGroup(CArray<CEngineScene*>& scenes) -- constructs the particle line group manager: sizes the point-light vertex shader table to five, looks up the line-group vertex shaders and the sprite-group pixel shaders by name, then builds the buffers
// Leaf: ??0CEnginePrimitiveManagerParticleLineGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Name fix (PLAN3 S2_PMC, Ego_r.pdb / FableWin.pdb): this constructor and its base constructor CEnginePrimitiveManager 0x00BACDB0 take the scene list as
//   `CArray<CEngineScene*>&` (both PDB sets for both); the row passed a stand-in pointer of the same width, so the bytes are unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC4D90, length 1345 bytes (`ret 4`, no EH frame). Vtable 0x012A6590.
// Callees: CEnginePrimitiveManager ctor @ 0x00BACDB0, CVertexShader() @ 0x00A62FB0, CPixelShader() @ 0x00A5EC00, CBaseClassNonCopyable() @ 0x0099A2F0,
//   CIndexBuffer() @ 0x00AC1EC0, vector<CVertexShader>::resize @ 0x00B6CBD0 (catalogued "std::vector::erase"; the call site passes
//   only the count 5), CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0, GetVertexShader @ 0x00A5D5F0 / GetPixelShader @ 0x00A5D720,
//   BuildBuffers @ 0x00BC3E10.
// Layout: engine/CEnginePrimitiveManagerParticleLineGroup.h has the PDB 16-byte CArray at +0x0c; retail's STLport vector is 12 bytes,
//   so every later member sits 4 lower (VertexShaderDisplacement +0x18, PixelShader +0x20 ... IndexBuffer +0x6c), restated locally.
// Shape: the vector is a real _Vector_base over an allocator temporary (its zero stores interleave with the next lea); element access
//   is `*(begin() + index)` with a SIGNED long index, which loads _M_start ahead of the pushes and folds the element offset.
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
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_BUILD_OWNER_PASS32
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexShader.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CPixelShader.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
struct CEngineSceneArray;
template <class T> class CArray;                  // engine/CArray.h (forward declaration only): the scene list the PDB constructors take
class CEngineScene;
class C3DVector;
class CEngineInternalPrimitiveBase;
class CEnginePrimitiveTypeList;
class CEngineSubPrimitiveBase;
class CEngineSubPrimitiveChain;
enum EEnginePrimitiveType;
enum EEngineRenderLayer;
enum ERenderPassType;
enum ERendered;
enum ESubPrimitiveType;
namespace NEngineShadowRenderer { class CShadowSceneContext; }
class CIndexBuffer { public:                              // 0x14 bytes
    void* _vtable;
    unsigned char _body[0x10];
    CIndexBuffer();                                // 0x00AC1EC0
};
class CEnginePrimitiveManager { public:                   // 0x0c bytes
public:
    // 0x0c bytes
    virtual ~CEnginePrimitiveManager();
    virtual CEngineInternalPrimitiveBase *CreateInternalPrimitive(EEnginePrimitiveType) = 0;   // slot 1
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList &) const = 0;                      // slot 2
    virtual void FrameStart();                                                                 // slot 3  0x00BACD90
    virtual void FrameEnd();                                                                   // slot 4  0x00BACDA0
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase &, ERenderPassType);               // slot 5  0x00B4A450
    virtual void RenderBoundingVolume(CEngineSubPrimitiveBase &);                              // slot 6  0x00B4A460
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &) = 0; // slot 7
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase &);           // slot 8  0x00B38810
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase &, const C3DVector &, unsigned long); // slot 9  0x00B38820
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase &, CEngineSubPrimitiveChain &, ESubPrimitiveType); // slot 10  0x00B38830
    virtual void RenderNonsortedPrimitives();                                                  // slot 11  0x00B38840
    virtual void AddStaticShadowData(CEngineInternalPrimitiveBase &, NEngineShadowRenderer::CShadowSceneContext &); // slot 12  0x00B38850
public:
    
    unsigned char _body[0x8];
    CEnginePrimitiveManager(CArray<CEngineScene*>& scenes);   // 0x00BACDB0
};
struct CEngineParticleConstantBlock { unsigned char _body[0x10]; };

class CEnginePrimitiveManagerParticleLineGroup : public CEnginePrimitiveManager { public:   // vtable 0x012A6590
    std::vector<CVertexShader> VertexShadersLinePointLights;   // +0x0c
    CVertexShader      VertexShaderDisplacement;   // +0x18
    CPixelShader       PixelShader;                // +0x20
    CPixelShader       PixelShaderStipple;         // +0x28
    CPixelShader       PixelShaderDisplacement;    // +0x30
    CVertexBufferWin32 VertexBuffer;               // +0x38
    CIndexBuffer       IndexBuffer;                // +0x6c
    CEngineParticleConstantBlock ConstantBlock[30];    // +0x80
    CEnginePrimitiveManagerParticleLineGroup(CArray<CEngineScene*>& scenes);
public:
    virtual ~CEnginePrimitiveManagerParticleLineGroup();
    virtual CEngineInternalPrimitiveBase *CreateInternalPrimitive(EEnginePrimitiveType);       // slot 1  0x00BC4CD0
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList &) const;                          // slot 2  0x00BC4C50
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase &, ERenderPassType);               // slot 5  0x00BC3F30
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &); // slot 7  0x00BC3E00
    private:
    void BuildBuffers();
    public:
                           // 0x00BC3E10
};

CEnginePrimitiveManagerParticleLineGroup::CEnginePrimitiveManagerParticleLineGroup(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    VertexShadersLinePointLights.resize(5);
    VertexShadersLinePointLights[0] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)21)->GetVertexShader("VSHADER_LINE_GROUP_DIRLIGHT_FOG");
    VertexShadersLinePointLights[1] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)21)->GetVertexShader("VSHADER_LINE_GROUP_DIRLIGHT_3POINTLIGHTS_FOG");
    VertexShadersLinePointLights[2] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)21)->GetVertexShader("VSHADER_LINE_GROUP_DIRLIGHT_3POINTLIGHTS_FOG");
    VertexShadersLinePointLights[3] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)21)->GetVertexShader("VSHADER_LINE_GROUP_DIRLIGHT_3POINTLIGHTS_FOG");
    VertexShadersLinePointLights[4] = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)21)->GetVertexShader("VSHADER_LINE_GROUP_DIRLIGHT_5POINTLIGHTS_FOG");
    VertexShaderDisplacement = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)21)->GetVertexShader("VSHADER_LINE_GROUP_DISPLACEMENT");
    PixelShader = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_SPRITE_GROUP");
    PixelShaderStipple = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_SPRITE_GROUP_STIPPLE");
    PixelShaderDisplacement = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_SPRITE_GROUP_DISPLACEMENT");
    BuildBuffers();
}