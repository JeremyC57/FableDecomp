// CEngineScreenEffectDisplacementRenderer::~CEngineScreenEffectDisplacementRenderer() -- free its scratch page; the members do the rest: an open capture block is restored, the shader references are released and the old render target is destroyed
// Leaf: ??1CEngineScreenEffectDisplacementRenderer@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B870A0, length 266 bytes. Vtable 0x012A3A94: slot 0 is the deleting destructor 0x00B89050; slots 11
// and 13 name the resource callbacks of this class.
// Shape: all of the class comes from the shared headers. The inline destructors expanded here are those of CRenderStateCaptureBlock
// (`if (Open) { Open = false; StateManager->RestoreCaptureBlock(); }`), CPixelShader, CVertexShader, CShaderBase, CRenderTarget and CSurface.
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE        // CPixelShader / CVertexShader: slot 1 is CShaderBase's (Ego_r)
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_DATA
#define FABLE_RETAIL_CPIXELSHADER
#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_DATA
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE_DTOR
#define FABLE_RETAIL_VT_CENGINESCREENEFFECTDISPLACEMENTRENDERER
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_OLDRENDERTARGET
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_FINISHSTENCIL
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_FREEMEMORYPAGE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#include "fable_compiler.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#include "engine/CSurface.h"
#include "engine/CEngineScreenEffectDisplacementRenderer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

CEngineScreenEffectDisplacementRenderer::~CEngineScreenEffectDisplacementRenderer()
{
    if (DynamicTexturePageHandle >= 0)
        NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().FreeMemoryPage(DynamicTexturePageHandle);
}
