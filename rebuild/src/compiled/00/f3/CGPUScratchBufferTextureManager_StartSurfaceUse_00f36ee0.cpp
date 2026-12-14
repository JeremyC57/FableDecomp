//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00f36ee0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?StartTextureUse@CGPUScratchBufferTextureManager@@QAEPAVCTexture@@J@Z
// Flags: /O2 /Oy /W3
// FableWin 0316ED10 and Ego_r 00B3C370. Existing typed caller 00B2B180.
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_GPU_SCRATCH_RESOURCES_PASS29
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_SURFACEUSE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SHADOW_BUFFERS_PASS27
#include "engine/CGPUScratchBufferTextureManager.h"

CTexture* CGPUScratchBufferTextureManager::StartTextureUse(long handle)
{
    return Resources[handle].Texture;
}
