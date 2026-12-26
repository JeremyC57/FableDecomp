// CEngineScreenEffectOutlineGlow::~CEngineScreenEffectOutlineGlow() -- free the dynamic texture page, close the outline render-state capture block, release the six outline/blur shaders (last declared first), uninitialise the saved render target's two surfaces and run the CEngineComponent base destructor
// Leaf: ??1CEngineScreenEffectOutlineGlow@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B898D0, length 336 bytes (tail `jmp` to the base destructor).
// Callees: CGPUScratchBufferTextureManager::FreeMemoryPage(long) @ 0x00F37030 (engine global @ 0x01436E98 + 0x3190),
//   CRenderStateManager::RestoreCaptureBlock @ 0x00A05840 (global @ 0x013CB508), CSurface::Uninitialise @ 0x009F2E20,
//   CBaseClass::~CBaseClass @ 0x0099A2E0, CEngineComponent::~CEngineComponent @ 0x00B59730 (landed).
// Vtables: 0x012A3B6C CEngineScreenEffectOutlineGlow, 0x0129A054 CPixelShader, 0x0129B3D0 CVertexShader,
//   0x0129A030 CShaderBase, 0x0122F84C CSurface (rtti-vtables.tsv).
// Layout: engine/CEngineScreenEffectOutlineGlow.h offsets (DynamicTexturePageHandle +0x24, OldRenderTarget +0x14c,
//   OutlineToBlurVertexShader +0x180 .. BlurToBackBufferPixelShader +0x1a8, OutlineRenderingCaptureBlock +0x1e0); the
//   header flattens the shader, render-target and capture-block members to byte arrays, so the class is modelled
//   locally with their real classes (needed for the destructor chain), as the landed CEngineScreenEffectGlowRenderer
//   destructor 0x00B5EE80. PDB CRenderTarget (0x24) = CBaseClass + RenderToSurface +4 + ZBufferSurface +0x14 (CSurface 0x10).
// Shape: the body frees the page unconditionally; member destructors inline in reverse order: the capture block
//   (`if (Open) { Open = false; Restore(); }`), each shader (own vtable, null-tested `dec ; jne ; call [vt]` release,
//   CShaderBase vtable), then the render target's implicit destructor (no vtable store): ZBufferSurface then
//   RenderToSurface (own vtable + Uninitialise), then ~CBaseClass; the base destructor is tail-called.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW_MEMBERS
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_FREEMEMORYPAGE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"
#include "engine/CEngineScreenEffectOutlineGlow.h"

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

CEngineScreenEffectOutlineGlow::~CEngineScreenEffectOutlineGlow()
{
    NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().FreeMemoryPage(DynamicTexturePageHandle);
}
