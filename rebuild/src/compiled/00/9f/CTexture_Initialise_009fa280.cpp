// CTexture::Initialise(const C2DExtentsI& size, long mipLevels, const CPixelFormat& format, unsigned long usage, ESurfacePool pool, bool, bool) -- release any texture held, derive the mip count (halve both extents while both are at least 8, plus one) when none is given, create the D3D texture on the render device; records the allocation source on success
// Leaf: ?Initialise@CTexture@@QAE_NABVC2DExtentsI@@JABVCPixelFormat@@KW4ESurfacePool@@_N3@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FA280, 181 bytes (+11 int3). `ret 1Ch` (seven arguments, the last two unused).
// Callees: IDirect3DTexture9::Release (slot 2, COM `__stdcall`), GFGetSystemManager 0x009A4EC0 (`__fastcall`; the display manager is at
//          +0x60, its D3DDevice at +0x58), IDirect3DDevice9::CreateTexture (slot 23, +0x5c), CTexture::CalcByteLength 0x009F9EE0. The
//          format's D3DFORMAT comes from the 0x24-byte records of GD3DFormats 0x0129BA40.
// Shape: the held texture is released through the COM slot with `this` pushed; the bitfield word is masked to clear
//        AllocationSource after the pointer is nulled; CalcDefaultMipMapCount is expanded (both extents unsigned, the width test at
//        the loop bottom); the device is fetched into a named local before the eight right-to-left pushes;
//        `hr < 0` is `test eax,eax ; jge` with `xor al,al` on the failure exit; AllocationSource = 1 is the masked `or`.
// Layout: engine/CTexture.h -- PD3DTexture +0x00, ByteLength (28 bits) + AllocationSource (4 bits) at +0x04.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_CREATE_BYTE_LENGTH_PASS32
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#include "engine/IDirect3DDevice9.h"
#include "engine/Direct3D9Types.h"
#include "engine/Direct3DTexture9.h"
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
#include "engine/CDisplayManager.h"
#include "engine/CSystemManager.h"
bool CTexture::Initialise(const C2DExtentsI& size, long mipLevels, const CPixelFormat& format, unsigned long usage, ESurfacePool pool, bool, bool)
{
    if (PD3DTexture) {
        PD3DTexture->Release();
        PD3DTexture = 0;
        AllocationSource = 0;
    }
    if (mipLevels <= 0)
        mipLevels = CalcDefaultMipMapCount(size);
    IDirect3DDevice9* device = GFGetSystemManager()->GetDisplayManager()->GetD3DDevice();
    if (device->CreateTexture(size.X, size.Y, mipLevels, usage, format.GetAsD3DPixelFormat(), pool, &PD3DTexture, 0) < 0)
        return false;
    AllocationSource = 1;
    CalcByteLength();
    return true;
}
