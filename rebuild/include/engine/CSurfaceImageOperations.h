#ifndef FABLE_ENGINE_CSURFACE_IMAGE_OPERATIONS_H
#define FABLE_ENGINE_CSURFACE_IMAGE_OPERATIONS_H
#ifdef FABLE_RETAIL_CSURFACE_READONLYLOCK_BODY
// Ego_r and FableWin, retail 0x009F3010. SaveAsTGA calls the whole-surface read-only lock.
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline CSurfaceLockedRect CSurface::ReadOnlyLock(unsigned long flags) const
{
    C2DExtentsI dimensions = GetDimensions();
    tagRECT rect;
    rect.left = rect.top = 0;
    rect.bottom = dimensions.Y;
    rect.right = dimensions.X;
    _D3DLOCKED_RECT locked;
    if (PD3DSurface->LockRect(&locked, &rect, flags | 0x10) >= 0) {
        CSurfaceLockedRect result;
        result.Dimensions = dimensions;
        result.Pitch = locked.Pitch;
        result.PMem = static_cast<unsigned char*>(locked.pBits);
        return result;
    }
    CSurfaceLockedRect result;
    result.Dimensions = C2DExtentsI(0,0);
    result.Pitch = 0;
    result.PMem = 0;
    return result;
}
#endif
#ifdef FABLE_RETAIL_CSURFACE_INITIALISE_AS_IMAGE_BODY
// Ego_r and FableWin, retail 0x009F3230. The device creates a scratch-pool surface.
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline bool CSurface::InitialiseAsImage(const C2DExtentsI& size, const CPixelFormat& format, bool)
{
    Uninitialise();
    C2DExtentsI dimensions(size);
    IDirect3DDevice9* device = GFGetSystemManager()->GetDisplayManager()->GetD3DDevice();
    long result = device->CreateOffscreenPlainSurface(dimensions.X, dimensions.Y, format.GetAsD3DPixelFormat(), 3, &PD3DSurface, 0);
    AllocationSource = 1;
    return result >= 0 ? true : false;
}
#endif
#endif
