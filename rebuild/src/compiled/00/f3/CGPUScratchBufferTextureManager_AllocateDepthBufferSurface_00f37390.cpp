// CGPUScratchBufferTextureManager::AllocateDepthBufferSurface(long,const C2DExtentsI&,const CPixelFormat&,long) -- allocate and initialise a depth surface resource
// Leaf: ?AllocateDepthBufferSurface@CGPUScratchBufferTextureManager@@QAEJJABVC2DExtentsI@@ABVCPixelFormat@@W4ESurfaceMultisampleType@@@Z
//   spelling (the multisample parameter is the global ESurfaceMultisampleType, from engine/ESurfaceMultisampleType.h: R489-3); engine/CGPUScratchBufferTextureManager.h declares it so. Old spelling bound by this row only (tracker rec).
// Retail 00f37390, 162 bytes. No manager header exists; native vectors are 12 bytes versus donor CArray's 16.
// Actual CSurface and CPixelFormat headers retained. CSurface constructor adapter writes its real fields and vtable 0122f84c (RTTI CSurface).
// Callees: AllocResourceEntry 00f372b0; operator new 00bfea1a; CSurface::InitialiseAsDepthBuffer 009f32a0; FreeResourceEntry 00f36f40.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F37390.
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SHADOW_BUFFERS_PASS27
#define FABLE_RETAIL_GPU_SCRATCH_RESOURCES_PASS29
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ALLOCATEDEPTHBUFFERSURFACE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_RESOURCEENTRY_ONE
#include "engine/CGPUScratchBufferTextureManager.h"

extern char g_HeadlessRendering;

long CGPUScratchBufferTextureManager::AllocateDepthBufferSurface(long page, const C2DExtentsI& dimensions, const CPixelFormat& format, ESurfaceMultisampleType multisample)
{
    long index = AllocResourceEntry(page);
    CResourceEntry* entry = &Resources[index];
    entry->Dimensions = dimensions;
    entry->PixelFormat = format;
    entry->MultiSampleType = multisample;
    entry->Surface = new CSurface;
    entry->ResourceType = RESOURCE_TYPE_DEPTH_BUFFER_SURFACE;
    entry->MemoryPool = SURFACE_POOL_DEFAULT_LOCATION;
    if (!g_HeadlessRendering && !entry->Surface->InitialiseAsDepthBuffer(dimensions, format, multisample, true)) {
        FreeResourceEntry(index);
        return -1;
    }
    return index;
}
