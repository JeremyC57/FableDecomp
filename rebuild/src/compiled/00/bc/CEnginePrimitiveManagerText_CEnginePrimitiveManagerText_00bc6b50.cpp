// CEnginePrimitiveManagerText::CEnginePrimitiveManagerText(CArray<CEngineScene*>& scenes) -- constructs the text primitive manager: looks up its two vertex shaders and two pixel shaders by name
// Leaf: ??0CEnginePrimitiveManagerText@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Name fix (PLAN3 S2_PMC, Ego_r.pdb / FableWin.pdb): this constructor and its base constructor CEnginePrimitiveManager 0x00BACDB0 take the scene list as
//   `CArray<CEngineScene*>&` (both PDB sets for both); the row passed a stand-in pointer of the same width, so the bytes are unchanged.
// Layout: local model reused from the landed 2DSprites ctor 0x00BAD040; vertex shader resource at engine data +0x2A90 here, pixel at +0x2A98.
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); the vertex shader resources are
// CEngineResourceManager::VShaderResources[bank] (retail +0x29C0 + 8*bank, FableWin.pdb inline GetVShaderResource) and the pixel one
// ShaderResourcePixel (+0x2A98, GetPShaderResource). Shader classes from the shared headers (CShaderResource::GetVertexShader /
// GetPixelShader const, Ego_r.pdb / FableWin.pdb); were a local CEngineData / g_pEngineData stand-in and local shader models.
// Kit N1_E1P0 (PLAN3 E1, round 11; parent-first, EXTRA_RULES N1_TCP-2): both PDBs' type records mark ~CEnginePrimitiveManagerText, ~CEnginePrimitiveManager and
//   ~CEnginePrimitiveRenderUtil `public virtual compiler-generated`. The model now declares none of them: CEnginePrimitiveManager sits on the shared
//   engine/CEnginePrimitiveRenderUtil.h (opt-in FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR, which leaves its destructor implicit) over
//   CBaseClassNonCopyable. So this unit emits ??1CEnginePrimitiveManagerText (EQ at 0x00BC7B20) and ??_GCEnginePrimitiveManagerText (EQ at 0x00BC7B00),
//   which call ~CBaseClassNonCopyable 0x0099A300 as retail does; both become Option S thin rows of this unit in the follow-on kit N1_E1EN. The constructor's bytes are unchanged.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE        // CPixelShader / CVertexShader: slot 1 is CShaderBase's (Ego_r)
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#include "engine/CEnginePrimitiveRenderUtil.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

struct CEngineSceneArray;
template <class T> class CArray;                  // engine/CArray.h (forward declaration only): the scene list the PDB constructors take
class CEngineScene;
// Types that the virtual functions below name (declarations only)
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
class CEnginePrimitiveManager : public CEnginePrimitiveRenderUtil {
public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType) = 0;
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList&) const = 0;
    virtual void FrameStart();
    virtual void FrameEnd();
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType);
    virtual void RenderBoundingVolume(CEngineSubPrimitiveBase&);
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&) = 0;
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase&);
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase&, const C3DVector&, unsigned long);
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase&, CEngineSubPrimitiveChain&, ESubPrimitiveType);
    virtual void RenderNonsortedPrimitives();
    virtual void AddStaticShadowData(CEngineInternalPrimitiveBase&, NEngineShadowRenderer::CShadowSceneContext&);
private:
 public:
    CEngineSceneArray* SceneList;                  // +0x04
    bool               Enable;                     // +0x08
    CEnginePrimitiveManager(CArray<CEngineScene*>& scenes);   // 0x00BACDB0
    void RegisterEnable(const CCharString& name);  // 0x00BACD80
};

class CEnginePrimitiveManagerText : public CEnginePrimitiveManager {
public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType);
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList&) const;
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType);
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&);
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase&, CEngineSubPrimitiveChain&, ESubPrimitiveType);
private:
 public:   // vtable 0x012A68B0
    CVertexShader  VertexShaderText;               // +0x0C
    CVertexShader  VertexShaderTextShadow;         // +0x14
    CPixelShader   PixelShaderText;                // +0x1C
    CPixelShader   PixelShaderTextShadow;          // +0x24
    CEnginePrimitiveManagerText(CArray<CEngineScene*>& scenes);
};

CEnginePrimitiveManagerText::CEnginePrimitiveManagerText(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    VertexShaderText = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)26)->GetVertexShader("VSHADER_TEXT");
    VertexShaderTextShadow = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)26)->GetVertexShader("VSHADER_TEXT_ALPHA_MASK");
    PixelShaderText = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_TEXT");
    PixelShaderTextShadow = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_TEXT_ALPHA_MASK");
}