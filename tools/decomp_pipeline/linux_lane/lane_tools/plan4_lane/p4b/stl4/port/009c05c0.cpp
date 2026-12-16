#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);                 // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                          // 0x00BFEA14



template <class T> class CArray : public std::vector<T, std::allocator<T> > { };

enum ESurfaceMultisampleType { SURFACE_MULTISAMPLE_NONE = 0 };
#include "engine/IDirect3D9.h"   // IDirect3D9 (slot 11 CheckDeviceMultiSampleType); engine/Direct3D9Types.h: _D3DFORMAT, D3DCAPS9
struct CPixelFormatInfo {                           // 36 bytes
    _D3DFORMAT D3DFormat;                           // +0x00
    long Info[8];
};
extern CPixelFormatInfo g_PixelFormatTable[];       // 0x0129BA40

class CPixelFormat {
public:
    long FormatIndex;
    _D3DFORMAT GetD3DFormat() const { return g_PixelFormatTable[FormatIndex].D3DFormat; }
};






















class CDisplayManager {
public:
    void EnumerateAntiAliasingModes(CArray<ESurfaceMultisampleType>& types);

    unsigned char _pad_000[0x54];
    IDirect3D9* D3D;                                // +0x54
    unsigned char _pad_058[0x5C - 0x58];
    D3DCAPS9 D3DDeviceCaps;                         // +0x5C (0x130 bytes)
    unsigned char _pad_18c[0x298 - 0x18C];
    CArray<CPixelFormat> BackBufferFormats;         // +0x298
    CArray<ESurfaceMultisampleType> MultisampleTypes;   // +0x2A4
};

void CDisplayManager::EnumerateAntiAliasingModes(CArray<ESurfaceMultisampleType>& types)
{
    std::set<ESurfaceMultisampleType> found;
    for (unsigned int i = 0; i < BackBufferFormats.size(); ++i) {
        for (unsigned int j = 0; j < MultisampleTypes.size(); ++j) {
            ESurfaceMultisampleType type = MultisampleTypes[j];
            if (D3D->CheckDeviceMultiSampleType(0, D3DDeviceCaps.DeviceType, BackBufferFormats[i].GetD3DFormat(), 0,
                                                (D3DMULTISAMPLE_TYPE)type, 0) == 0)
                found.insert(MultisampleTypes[j]);
        }
    }
    types.clear();
    types.reserve(found.size());
    for (std::set<ESurfaceMultisampleType>::iterator it = found.begin(); it != found.end(); ++it)
        types.push_back(*it);
}