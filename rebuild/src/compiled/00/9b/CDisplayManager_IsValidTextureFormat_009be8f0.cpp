// CDisplayManager::IsValidTextureFormat(const CPixelFormat& format) -- ask Direct3D whether a texture of this format can be made on the current display mode
// Leaf: ?IsValidTextureFormat@CDisplayManager@@QAE_NABVCPixelFormat@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BE8F0, 53 bytes. The table is ?GD3DFormats@@3QBVCD3DFormatInfo@@B 0x0129BA40.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_ISVALIDTEXTUREFORMAT
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_ASSIGN
#define FABLE_RETAIL_CSURFACE_GETD3DSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/Direct3DSurface9.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/IDirect3D9.h"
#include "engine/CDisplayManager.h"

bool CDisplayManager::IsValidTextureFormat(const CPixelFormat& format)
{
    return D3D->CheckDeviceFormat(D3DDeviceCaps.AdapterOrdinal, D3DDeviceCaps.DeviceType, CurrentMode.Format, 0, D3DRTYPE_TEXTURE, format.GetAsD3DPixelFormat()) >= 0;
}
