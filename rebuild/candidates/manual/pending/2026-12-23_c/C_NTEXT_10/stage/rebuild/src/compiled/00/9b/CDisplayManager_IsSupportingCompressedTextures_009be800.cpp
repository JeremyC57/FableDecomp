// CDisplayManager::IsSupportingCompressedTextures() -- ask Direct3D whether a DXT1 texture can be made on the current display mode
// Leaf: ?IsSupportingCompressedTextures@CDisplayManager@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BE800, 41 bytes. Callee: IDirect3D9::CheckDeviceFormat (vtable slot 10).
// Layout: D3D +0x54, D3DDeviceCaps +0x5C (DeviceType, AdapterOrdinal), CurrentMode.Format +0x1C4, as the sibling 0x009BE830.
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_COMPRESSEDTEXTURES
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#include "fable_compiler.h"
#include "engine/Direct3D9Types.h"
#include "engine/IDirect3D9.h"
#include "engine/Direct3DSurface9.h"
#include "engine/CDisplayManager.h"

bool CDisplayManager::IsSupportingCompressedTextures()
{
    if (D3D->CheckDeviceFormat(D3DDeviceCaps.AdapterOrdinal, D3DDeviceCaps.DeviceType, CurrentMode.Format, 0,
                               D3DRTYPE_TEXTURE, D3DFMT_DXT1) >= 0)
        return true;
    return false;
}
