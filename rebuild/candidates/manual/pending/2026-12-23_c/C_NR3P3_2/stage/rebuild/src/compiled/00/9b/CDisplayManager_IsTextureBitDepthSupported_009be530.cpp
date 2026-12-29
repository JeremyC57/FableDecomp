// CDisplayManager::IsTextureBitDepthSupported(unsigned long bit_depth) -- is there an RGBA format of this bit depth that the device takes for a texture in the current display mode?
// Leaf: ?IsTextureBitDepthSupported@CDisplayManager@@QAE_NK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BE530, 96 bytes. Walks GD3DFormats 0x0129BA40 (records of 0x24 bytes) to the record whose
// BitDepth is -1; for each record of type PF_TYPE_RGBA with the asked depth it calls IDirect3D9::CheckDeviceFormat (slot 10).
// The class is engine/CDisplayManager.h (switch FABLE_RETAIL_CDISPLAYMANAGER_TEXTURE_BIT_DEPTH declares the member).
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_TEXTURE_BIT_DEPTH
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTEXTURE
#include "fable_string.h"
#include "engine/CD3DFormatInfo.h"
#include "engine/IDirect3D9.h"
#include "engine/CDisplayManager.h"

bool CDisplayManager::IsTextureBitDepthSupported(unsigned long bit_depth)
{
    for (const CD3DFormatInfo* info = GD3DFormats; info->BitDepth != -1; ++info)
        if (info->PFType == PF_TYPE_RGBA && bit_depth == info->BitDepth && D3D->CheckDeviceFormat(D3DDeviceCaps.AdapterOrdinal, D3DDeviceCaps.DeviceType, CurrentMode.Format, 0, 3 /* D3DRTYPE_TEXTURE */, info->D3DFormat) >= 0)
            return true;
    return false;
}
