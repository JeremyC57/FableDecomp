// CEnginePrimitiveManagerRepeatedStaticMeshes::CEnginePrimitiveManagerRepeatedStaticMeshes(CArray<CEngineScene*>& scenes) -- constructs the repeated static mesh manager: registers EnableRepeatedMeshes, looks up the plain / stipple / depth-shadowed shader pairs (and the colour-buffer-shadowed pairs when the texture quality allows), points the active shadowed shaders at the depth-buffer set and allocates the 16-aligned SIMD variable block
// Leaf: ??0CEnginePrimitiveManagerRepeatedStaticMeshes@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B99D90, length 1808 bytes (`ret 4`, no EH frame). Vtable 0x012A3E9C.
// Callees: CEnginePrimitiveGroupManager ctor @ 0x00BEBC30, CPixelShader() @ 0x00A5EC00, CVertexShader() @ 0x00A62FB0,
//   AddEnableConsoleVariable @ 0x00BACD80, CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0, GetVertexShader @ 0x00A5D5F0 / GetPixelShader @ 0x00A5D720,
//   CalculateTextureMemoryFromQuality @ 0x009BEE00 (thiscall on the global at 0x01436E1C; `cmp eax,0x578 / jb`),
//   AllocateAligned @ 0x009F2BE0 (`__fastcall`, size 0xC00, alignment 0x10).
// Layout: engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h offsets hold (0x94 bytes); its shader members are opaque byte arrays,
//   so the class is restated locally with the real shader types (models as the landed 0x00BAD040).
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); the vertex shader resources are
// CEngineResourceManager::VShaderResources[bank] (retail +0x29C0 + 8*bank, FableWin.pdb inline GetVShaderResource) and the pixel one
// ShaderResourcePixel (+0x2A98, GetPShaderResource). Shader classes from the shared headers (CShaderResource::GetVertexShader /
// GetPixelShader const, Ego_r.pdb / FableWin.pdb); were a local CEngineData / g_pEngineData stand-in and local shader models.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_TABLE
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_OVERRIDES
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_PIXELSHADERVERSION
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
namespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }   // 0x01436E1C
class CMemoryAllocator { public: static void* __fastcall AllocateAligned(unsigned long, long); };   // 0x009F2BE0

CEnginePrimitiveManagerRepeatedStaticMeshes::CEnginePrimitiveManagerRepeatedStaticMeshes(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManagerMeshBase(scenes)
{
    AddEnableConsoleVariable("EnableRepeatedMeshes");
    PixelShader = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_REPEATED_MESH");
    VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)14)->GetVertexShader("VSHADER_REPEATED_MESH");
    PixelShaderStippleAlpha = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_REPEATED_MESH_STIPPLE_ALPHA");
    VertexShaderStippleAlpha = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)14)->GetVertexShader("VSHADER_REPEATED_MESH_STIPPLE_ALPHA");
    PixelShaderDepthBufferShadowed = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_REPEATED_MESH_SHADOWED");
    VertexShaderDepthBufferShadowed = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)14)->GetVertexShader("VSHADER_REPEATED_MESH_SHADOWED");
    PixelShaderDepthBufferShadowedStippleAlpha = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_REPEATED_MESH_SHADOWED_STIPPLE_ALPHA");
    VertexShaderDepthBufferShadowedStippleAlpha = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)14)->GetVertexShader("VSHADER_REPEATED_MESH_SHADOWED_STIPPLE_ALPHA");
    if (NEngineInternal::GPDisplayManager->GetPixelShaderVersion() >= 1400)
    {
        PixelShaderColourBufferShadowed = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_REPEATED_MESH_COLBUFF_SHADOWED");
        VertexShaderColourBufferShadowed = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)14)->GetVertexShader("VSHADER_REPEATED_MESH_COLBUFF_SHADOWED");
        PixelShaderColourBufferShadowedStippleAlpha = NEngineInternal::GPResourceManager->GetPShaderResource()->GetPixelShader("PSHADER_REPEATED_MESH_COLBUFF_SHADOWED_STIPPLE_ALPHA");
        VertexShaderColourBufferShadowedStippleAlpha = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)14)->GetVertexShader("VSHADER_REPEATED_MESH_COLBUFF_SHADOWED_STIPPLE_ALPHA");
    }
    PixelShaderShadowed = &PixelShaderDepthBufferShadowed;
    VertexShaderShadowed = &VertexShaderDepthBufferShadowed;
    PixelShaderShadowedStippleAlpha = &PixelShaderDepthBufferShadowedStippleAlpha;
    VertexShaderShadowedStippleAlpha = &VertexShaderDepthBufferShadowedStippleAlpha;
    SIMDVariableBlock = (CSIMDVariableBlock*)CMemoryAllocator::AllocateAligned(0xc00, 0x10);
}
