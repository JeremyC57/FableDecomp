// CGPUScratchBufferTextureManager::CGPUScratchBufferTextureManager() -- the CBase base constructor, this class's vtable, then fifteen zero words at +4..+0x3c and a cleared flag byte at +0x40
// Leaf: ??0CGPUScratchBufferTextureManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F37520, length 80 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0. Vtable 0x01301CE4 = CGPUScratchBufferTextureManager (rtti-vtables.tsv). Shape: every store after the vtable store (the five
// CArray members, as in the destructor row 0x00F37570), one zero register; `this` is returned.
#include "engine/CArray.h"
#include "engine/CBaseClassNonCopyable.h"
class CTexture;
class CSurface;
class CGPUScratchBufferTextureManager : public CBaseClassNonCopyable {
public:
    struct CResourceEntry {                                              // 0x2c bytes (Ego_r.pdb; no containers)
        long ResourceType;                                               // EResourceType
        CTexture* Texture;
        CSurface* Surface;
        long PageIndex;
        long Dimensions[2];                                              // C2DExtentsI
        long NoLevels;
        long PixelFormat;                                                // CPixelFormat
        long MultiSampleType;                                            // ESurfaceMultisampleType
        unsigned long UseageFlags;
        long MemoryPool;                                                 // ESurfacePool
    };
    struct CResourcePage {                                               // 0x1c bytes
        long ScratchPool;                                                // +0x00
        CArray<long> ResourceList;                                       // +0x04
        unsigned char* NextFreeBufferAddress;                            // +0x10
        long FreeSpaceSize;                                              // +0x14
        bool EnableAutoRestore;                                          // +0x18
    };
    struct CScratchPool {                                                // 8 bytes
        unsigned char* Buffer;
        long BufferSize;
    };
    CGPUScratchBufferTextureManager();                                   // retail ctor stores the vtable at 0x00F3752C
    virtual ~CGPUScratchBufferTextureManager();
    void FreeMemoryPage(long index);                                     // 0x00F37030
    CArray<CResourceEntry> Resources;                                    // +0x04
    CArray<CResourcePage> MemoryPages;                                   // +0x10
    CArray<CScratchPool> ScratchPools;                                   // +0x1c
    CArray<long> FreeTexturePageSlots;                                   // +0x28
    CArray<long> FreeTextureSlots;                                       // +0x34
    bool ShutdownFlag;                                                   // +0x40
};

CGPUScratchBufferTextureManager::CGPUScratchBufferTextureManager()
    : ShutdownFlag(false)
{
}
