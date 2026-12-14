// Leaf: ?StartSurfaceUse@CGPUScratchBufferTextureManager@@QAEPAVCSurface@@J@Z
// Flags: /O2 /Oy /W3
// FableWin 0316F0D0 and Ego_r 00B3C3A0. Existing typed caller 00BAC0F0.
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_GPU_SCRATCH_RESOURCES_PASS29
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_SURFACEUSE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SHADOW_BUFFERS_PASS27
#include "engine/CGPUScratchBufferTextureManager.h"

CSurface* CGPUScratchBufferTextureManager::StartSurfaceUse(long handle)
{
    return Resources[handle].Surface;
}
