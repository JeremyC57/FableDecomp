// CCompositeSurfaceCache::UpdateResourceSize() -- SetResourceSize(4 + the graphic frame data's size when a frame is attached, else 4)
// Leaf: ?UpdateResourceSize@CCompositeSurfaceCache@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2AFD0, length 43 bytes (+ int3 padding).
// Callees: CGraphicFrameData::Sizeof @ 0x009FCBF0 (on the frame data block), CResource::SetResourceSize @ 0x009FBF20 (called on both
// paths: the compiler duplicates the tail, the constant path keeps the value in eax).
// The size is the handle's own 4 bytes plus the referenced block (CGraphicFrame::Sizeof, inline).
// The unit also holds ReleaseTexture 0x00B2B120 (row 00b2b120 includes it): retail expands UpdateResourceSize in it, an ordinary
// function of the same source file.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_VT_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_SIZEOF
#define FABLE_RETAIL_CGRAPHICFRAMEDATA_TEXTUREQUADUVS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_TEXTURE_MIP_REDUCE_PASS29
#define FABLE_RETAIL_CCOMPOSITESURFACECACHE_RELEASETEXTURE
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CCompositeSurfaceCache.h"

void CCompositeSurfaceCache::UpdateResourceSize()
{
    SetResourceSize(GraphicFrame.Sizeof());
}

void CCompositeSurfaceCache::ReleaseTexture()
{
    unsigned long width = GraphicFrame.GetWidth();
    unsigned long height = GraphicFrame.GetHeight();
    unsigned long smaller = width < height ? width : height;      // Dinkumware min(height, width): `_Right < _Left ? _Right : _Left`
    if (smaller > Owner->MinRenderTargetSize) {
        Owner->TextureManager.ReduceMipmapLevel(GraphicFrame, ManagedTexture, 1);
        UpdateResourceSize();
    }
}
