#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);                 // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                          // 0x00BFEA14



template <class T> class CArray : public std::vector<T, std::allocator<T> > { };

class C2DExtentsI { public:
    long X;                                         // +0x00
    long Y;                                         // +0x04
    C2DExtentsI() {}
    C2DExtentsI(const C2DExtentsI& other) : X(other.X), Y(other.Y) {}
};

class CDisplayModeDesc {                            // 16 bytes
public:
    C2DExtentsI Dimensions;                         // +0x00
    long BitsPerPixel;                              // +0x08
    long RefreshRate;                               // +0x0C
    bool operator<(const CDisplayModeDesc& other) const;
};
#include "engine/IDirect3D9.h"   // IDirect3D9 (d3d9.h slots 6/7); engine/Direct3D9Types.h: _D3DFORMAT, D3DDISPLAYMODE
struct CPixelFormatInfo {                           // 36 bytes
    _D3DFORMAT D3DFormat;                           // +0x00
    long Info[8];
};
extern CPixelFormatInfo g_PixelFormatTable[];       // 0x0129BA40

class CPixelFormat {
public:
    long FormatIndex;
    _D3DFORMAT GetD3DFormat() const { return g_PixelFormatTable[FormatIndex].D3DFormat; }
public:
    unsigned long GetColourDepth() const;   // 0x009E3820
};



















class CDisplayManager {
public:
    void EnumerateDisplayModes(CArray<CDisplayModeDesc>& modes, C2DExtentsI minSize, C2DExtentsI maxSize);

    unsigned char _pad_000[0x54];
    IDirect3D9* D3D;                                // +0x54
    unsigned char _pad_058[0x298 - 0x58];
    CArray<CPixelFormat> BackBufferFormats;         // +0x298
};

void CDisplayManager::EnumerateDisplayModes(CArray<CDisplayModeDesc>& modes, C2DExtentsI minSize, C2DExtentsI maxSize)
{
    std::set<CDisplayModeDesc> found;
    for (unsigned int i = 0; i < BackBufferFormats.size(); ++i) {
        CPixelFormat format = BackBufferFormats[i];
        _D3DFORMAT d3dFormat = format.GetD3DFormat();
        long count = D3D->GetAdapterModeCount(0, d3dFormat);
        for (long mode = 0; mode < count; ++mode) {
            D3DDISPLAYMODE desc;
            if (D3D->EnumAdapterModes(0, d3dFormat, mode, &desc) == 0 &&
                desc.Width >= (unsigned long)minSize.X && desc.Height >= (unsigned long)minSize.Y &&
                desc.Width <= (unsigned long)maxSize.X && desc.Height <= (unsigned long)maxSize.Y) {
                CDisplayModeDesc modeDesc;
                modeDesc.Dimensions.X = desc.Width;
                modeDesc.Dimensions.Y = desc.Height;
                modeDesc.BitsPerPixel = format.GetColourDepth();
                modeDesc.RefreshRate = desc.RefreshRate;
                found.insert(modeDesc);
            }
        }
    }
    modes.clear();
    modes.reserve(found.size());
    for (std::set<CDisplayModeDesc>::iterator it = found.begin(); it != found.end(); ++it)
        modes.push_back(*it);
}