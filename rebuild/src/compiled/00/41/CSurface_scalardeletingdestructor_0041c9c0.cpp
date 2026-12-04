// Leaf: ??_GCSurface@@UAEPAXI@Z
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP
#include "engine/Direct3DSurface9.h"
#define FABLE_RETAIL_CSURFACE
#include "engine/CSurface.h"

CSurface::CSurface(const CSurface& other)
{
    PD3DSurface = other.PD3DSurface;
    AllocationSource = other.AllocationSource;
    if (AllocationSource == 2)
        PAllocatedMemory = other.PAllocatedMemory;
    if (PD3DSurface)
        PD3DSurface->AddRef();
}