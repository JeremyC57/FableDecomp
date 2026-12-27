// CEngineBillboardGenerator::CEngineBillboardGenerator() -- construct the billboard generator engine component: the render-util and engine-component bases, then the VSHADER_STATIC_DIRLIGHT_FOG vertex shader (vertex shader bank 1) and the PSHADER_TEXTURE_DIFFUSE pixel shader from the engine resource manager
// Leaf: ??0CEngineBillboardGenerator@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8B630, length 333 bytes, `ret`, returns `this`.
// Name: FableWin.pdb `??0CEngineBillboardGenerator@@QAE@XZ`; the final vtables 0x012A3BF4 (+0) / 0x012A3BFC (+4, the CEngineComponent
//   subobject) are its two. Label correction: the catalog spelling is right here, but the same label was propagated to the
//   colour-filter ctor 0x00B5A1D0 (landed as CEngineScreenEffectColourFilter).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0 (FableWin `??0CBaseClassNonCopyable@@IAE@XZ`, protected; catalog
//   "CBase::CBase"), CEngineComponent::CEngineComponent 0x00B59710 (catalog "CNavigationLayer::CNavigationLayer" is propagated),
//   CVertexShader::CVertexShader 0x00A62FB0 and CPixelShader::CPixelShader 0x00A5EC00 (catalog "CBaseIntelligentPointer"),
//   CCharString::CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 (catalog "_Cons_val<...>" for the dtor),
//   CShaderResource::GetVertexShader(const CCharString&) const 0x00A5D5F0 / GetPixelShader(const CCharString&) const 0x00A5D720
//   (FableWin names; catalog "GetPixelShader" on both). Vtables: 0x012A3BD0 CEnginePrimitiveRenderUtil (its ctor inlined; the
//   out-of-line copy is 0x00B8B5E0), 0x0129B3D0 CVertexShader, 0x0129A054 CPixelShader, 0x0129A030 CShaderBase.
// Inlines (FableWin.pdb names): CEngineResourceManager::GetVShaderResource(EShaderBankNo) const / GetPShaderResource() const,
//   CVertexShader::operator= (returns const&) / CPixelShader::operator= (returns void, nulls Data after the release),
//   ~CVertexShader / ~CPixelShader / ~CShaderBase for the by-value temporaries, C*ShaderData::Release / AddReference /
//   CountReferences. Shape: the pixel shader resource is fetched into a local BEFORE the name string is built (retail holds it
//   in edi across the CCharString ctor); the vertex resource is read after its string. operator= releases through a local copy
//   of Data (`mov ecx,[edi+4] ; test ; dec [ecx+N] ; jne`), the temporaries' dtors through Release() (`mov edi,[eax+N] ; dec edi`).
// Globals: 0x01436E98 the engine resource manager; VShaderResources +0x29C0 (bank 1 = +0x29C8), ShaderResourcePixel +0x2A98. The EShaderBankNo
//   enumerator for bank 1 has no recovered name (cast literal).
// Classes: all from the shared headers. ~CEngineBillboardGenerator (0x00B8C7C0) and ~CEnginePrimitiveRenderUtil are compiler-made in both PDBs, so no
//   destructor is declared. This object holds the class's tables 0x012A3BF4 / 0x012A3BFC and with them 0x00B8C7A0, 0x00B8C790 and 0x00B8C7C0.
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE        // CPixelShader / CVertexShader: slot 1 is CShaderBase's (Ego_r)
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_CTOR_DECL
#define FABLE_RETAIL_CENGINEBILLBOARDGENERATOR
#define FABLE_RETAIL_CENGINEBILLBOARDGENERATOR_RENDERBILLBOARD
#include "fable_string.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#include "engine/CEngineBillboardGenerator.h"
CEnginePrimitiveRenderUtil::CEnginePrimitiveRenderUtil() { }              // row 0x00B8B5E0; expanded below, as in retail
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
CEngineBillboardGenerator::CEngineBillboardGenerator()
{
    VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)1)->GetVertexShader("VSHADER_STATIC_DIRLIGHT_FOG");
    const CShaderResource* pixelResource = NEngineInternal::GPResourceManager->GetPShaderResource();
    PixelShader = pixelResource->GetPixelShader("PSHADER_TEXTURE_DIFFUSE");
}