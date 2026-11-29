// CDisplayManager::GetBestBooleanAlphaTextureFormat(long bitDepth, CPixelFormat& out) -- among the RGB texture formats of the requested bit depth with red/green/blue and alpha channels that the device supports, pick the one with the fewest alpha bits (1-bit alpha first)
// Leaf: GetBestBooleanAlphaTextureFormat
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BE750, length 168 bytes (+ int3 padding), `ret 8`.
// Callees: IDirect3D9::CheckDeviceFormat (COM slot 10, `call [edx+28h]`, `this` pushed), CPixelFormat::Initialise(D3DFORMAT)
// @ 0x009E3830.
// Globals: the pixel-format table @ 0x0129BA40 (36-byte CD3DFormatInfo records ended by BitDepth -1; PFType 2 = RGB).
// Layout: PDB CDisplayManager: D3D +0x54, D3DDeviceCaps.DeviceType +0x5c / AdapterOrdinal +0x60, CurrentMode.Format +0x1c4
// (the model of the landed sibling GetBestSignedTextureFormat 0x009BE590).
// Shape: the sibling's indexed `for` (strength-reduced to &info->BitDepth) without an early return: every candidate is
// filtered by type, depth, positive R/G/B/alpha, `best == 0 || AlphaBits < best->AlphaBits` and the device check
// (usage 0); the best record initialises the output.
// IDirect3D9: the shared header (d3d9.h slot order and SDK parameter types; engine/IDirect3D9.h).
// Naming (NF491 sr491): self ?GetBestBooleanAlphaTextureFormat@CDisplayManager@@QAE_NJAAVCPixelFormat@@@Z -> ?GetBestBooleanAlphaTextureFormat@CDisplayManager@@QAE_NKAAVCPixelFormat@@@Z (int p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#include "engine/IDirect3D9.h"













enum { D3DRTYPE_TEXTURE = 3 };

#include "engine/CD3DFormatInfo.h"   // CD3DFormatInfo + GD3DFormats 0x0129BA40 (NF28: was a local struct model and g_D3DFormatInfo)


class CPixelFormat { public:
    long FormatIndex;                              // +0
    void Initialise(_D3DFORMAT d3dFormat);               // 0x009E3830
};

class CDisplayManager { public:
    unsigned char _pad[0x54];                      // vptr slot, SystemManager, PRenderManager, surfaces, back-buffer copy texture
    IDirect3D9*   D3D;                             // +0x54
    void*         D3DDevice;                       // +0x58
    D3DDEVTYPE    DeviceType;                      // +0x5c D3DDeviceCaps.DeviceType
    unsigned long AdapterOrdinal;                  // +0x60 D3DDeviceCaps.AdapterOrdinal
    unsigned char _caps[0x1c4 - 0x64];             // rest of the caps, extents, flags, formats, window handle, mode size
    D3DFORMAT     CurrentModeFormat;               // +0x1c4 CurrentMode.Format
    bool GetBestBooleanAlphaTextureFormat(unsigned long bitDepth, CPixelFormat& out);
};

bool CDisplayManager::GetBestBooleanAlphaTextureFormat(unsigned long bitDepth, CPixelFormat& out)
{
    const CD3DFormatInfo* best = 0;
    for (long i = 0; GD3DFormats[i].BitDepth != -1; ++i) {
        const CD3DFormatInfo& info = GD3DFormats[i];
        if (info.PFType == 2 && info.BitDepth == bitDepth && info.RBits > 0 && info.GBits > 0 && info.BBits > 0 && info.AlphaBits > 0
            && (best == 0 || info.AlphaBits < best->AlphaBits)
            && D3D->CheckDeviceFormat(AdapterOrdinal, DeviceType, CurrentModeFormat, 0, D3DRTYPE_TEXTURE, info.D3DFormat) >= 0)
            best = &info;
    }
    if (best != 0) {
        out.Initialise(best->D3DFormat);
        return true;
    }
    return false;
}