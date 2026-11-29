// 00b869a0 FinishDisplacementRendering
// Flags: default
// Leaf: ?FinishDisplacementRendering@CEngineScreenEffectDisplacementRenderer@@QAEXXZ
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_OLDRENDERTARGET
#define FABLE_RETAIL_PASS31_DISPLACEMENT_TYPED_VIEWPORT
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_SETVIEWPORT
#define FABLE_RETAIL_CDISPLAYMANAGER_RENDERTARGET
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_FREEMEMORYPAGE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#include "engine/Direct3D9Types.h"
#include "engine/CEngineScreenEffectDisplacementRenderer.h"
#include "engine/CDisplayManager.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"

namespace NEngineInternal {
extern CDisplayManager* GPDisplayManager;
extern CEngineResourceManager* GPResourceManager;
}

void CEngineScreenEffectDisplacementRenderer::FinishDisplacementRendering()
{
    if (PeekRenderEnabled()) {
        NEngineInternal::GPDisplayManager->SetRenderTarget(OldRenderTarget);
        NEngineInternal::GPDisplayManager->SetViewport(OldViewport);
        OldRenderTarget.Uninitialise();
        if (!PeekRenderEnabled()) {
            NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().EndTextureUse(DisplacementTextureHandle);
            DisplacementTexture = 0;
        }
    }
}
