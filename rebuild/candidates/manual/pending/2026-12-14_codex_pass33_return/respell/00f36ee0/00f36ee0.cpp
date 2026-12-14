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
