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
// Globals: 0x01436E98 the engine resource manager (spelling NEngineInternal::GPResourceManager is descriptive, see NOTES); retail
//   VShaderResources +0x29C0 (CCountedPointer<CShaderResource>[27]; bank 1 = +0x29C8), ShaderResourcePixel +0x2A98 -- the Ego_r
//   offsets less 0xF34 (engine/CEngineResourceManager.h is 0x230 off for these members: header debt, so the class is modelled
//   locally). The EShaderBankNo enumerator for bank 1 has no recovered name (cast literal).
// Layout: Ego_r.pdb CEngineBillboardGenerator VertexShader +0x10, PixelShader +0x18; CEngineComponent GlobalPointerAddress +0x04,
//   RenderEnabled +0x08, KeepAlive +0x09; CVertexShaderData ReferenceCount +0x10, CPixelShaderData ReferenceCount +0x08. The
//   flattened engine headers carry the vptr as a data member, so the polymorphic classes are modelled locally.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEBILLBOARDGENERATOR
#define FABLE_RETAIL_CENGINEBILLBOARDGENERATOR_RENDERBILLBOARD
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#include "engine/CEngineBillboardGenerator.h"

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

CEngineBillboardGenerator::CEngineBillboardGenerator()
{
    VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)1)->GetVertexShader("VSHADER_STATIC_DIRLIGHT_FOG");
    const CShaderResource* pixelResource = NEngineInternal::GPResourceManager->GetPShaderResource();
    PixelShader = pixelResource->GetPixelShader("PSHADER_TEXTURE_DIFFUSE");
}
