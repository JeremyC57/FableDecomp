// CEngineScreenEffectGlowRenderer::FinishWithDynamicTextures() -- hand the four glow texture handles back to the engine's texture pool, then null the four texture pointers
// Leaf: ?FinishWithDynamicTextures@CEngineScreenEffectGlowRenderer@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B5EC90, length 77 bytes.
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_FREEMEMORYPAGE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER
#define FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_FINISHWITHDYNAMICTEXTURES
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"
#include "engine/CEngineScreenEffectGlowRenderer.h"

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

void CEngineScreenEffectGlowRenderer::FinishWithDynamicTextures()
{
    CGPUScratchBufferTextureManager& textures = NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager();
    textures.EndTextureUse(GlowTexture256Handle);
    textures.EndTextureUse(GlowTexture64Handle);
    textures.EndTextureUse(GlowTexture64AltHandle);
    textures.EndTextureUse(GlowTexture16Handle);
    GlowTexture256 = 0;
    GlowTexture64 = 0;
    GlowTexture64Alt = 0;
    GlowTexture16 = 0;
}
