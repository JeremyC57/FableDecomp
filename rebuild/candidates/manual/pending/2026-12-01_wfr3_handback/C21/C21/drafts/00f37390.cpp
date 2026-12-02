// CGPUScratchBufferTextureManager::AllocateDepthBufferSurface(long,const C2DExtentsI&,const CPixelFormat&,long) -- allocate and initialise a depth surface resource
// Leaf: ?AllocateDepthBufferSurface@CGPUScratchBufferTextureManager@@QAEJJABVC2DExtentsI@@ABVCPixelFormat@@W4ESurfaceMultisampleType@@@Z
// NF543 (2026-11-30; item 1, NF542 screen, NF533-1 header test): the self ?AllocateDepthBufferSurface@CGPUScratchBufferTextureManager@@QAEJJABVC2DExtentsI@@ABVCPixelFormat@@J@Z respelled to the Ego_r.pdb / FableWin.pdb
//   spelling (the multisample parameter is the global ESurfaceMultisampleType, from engine/ESurfaceMultisampleType.h: R489-3); engine/CGPUScratchBufferTextureManager.h declares it so. Old spelling bound by this row only (tracker rec).
// Retail 00f37390, 162 bytes. No manager header exists; native vectors are 12 bytes versus donor CArray's 16.
// Actual CSurface and CPixelFormat headers retained. CSurface constructor adapter writes its real fields and vtable 0122f84c (RTTI CSurface).
// Callees: AllocResourceEntry 00f372b0; operator new 00bfea1a; CSurface::CreateDepthBufferSurface 009f32a0; FreeResourceEntry 00f36f40.
// wfr3 C21 (2026-12-02): the CSurfaceNative adapter (manual vtable store through the g_CSurfaceVtable stand-in, CreateDepthBufferSurface
//   stand-in) replaced by the retail engine/CSurface.h class (FABLE_RETAIL_CSURFACE: inline ctor, inline virtual dtor, vftable
//   0x0122F84C) and its FABLE_RETAIL_SHADOW_BUFFERS_PASS27 declaration of Ego_r.pdb / FableWin.pdb
//   ?InitialiseAsDepthBuffer@CSurface@@QAE_NABVC2DExtentsI@@ABVCPixelFormat@@W4ESurfaceMultisampleType@@_N@Z (0x009F32A0).
class C2DExtentsI { public: long Width, Height; };
#include "engine/CPixelFormat.h"
#include "engine/ESurfaceMultisampleType.h"
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY   // the inline ~CSurface (Uninitialise in place), as the TU-mate 0x00F36D30: the gained ??_GCSurface is retail's 36-byte 0x0041C9C0
#define FABLE_RETAIL_SHADOW_BUFFERS_PASS27
#include "engine/CSurface.h"
extern char g_HeadlessRendering; // 0143e968
class CTexture;
class CGPUScratchBufferTextureManager { public:
    struct CResourceEntry {
        long ResourceType; CTexture* Texture; CSurface* Surface; long PageIndex;
        C2DExtentsI Dimensions; long NoLevels; CPixelFormat PixelFormat;
        long MultiSampleType; unsigned long UseageFlags; long MemoryPool;
    };
    void* Vtable; CResourceEntry* FirstResource; CResourceEntry* LastResource; CResourceEntry* EndResource;
    private:
    long AllocResourceEntry(long);
    public:
 // 00f372b0
    long AllocateDepthBufferSurface(long,const C2DExtentsI&,const CPixelFormat&,ESurfaceMultisampleType);
private:
    void FreeResourceEntry(long);   // 0x00F36F40
};
long CGPUScratchBufferTextureManager::AllocateDepthBufferSurface(long page,const C2DExtentsI& dimensions,const CPixelFormat& format,ESurfaceMultisampleType multisample)
{
    long index=AllocResourceEntry(page);
    CResourceEntry* entry=&FirstResource[index];
    entry->Dimensions=dimensions;
    entry->PixelFormat=format;
    entry->MultiSampleType=multisample;
    entry->Surface=new CSurface;
    entry->ResourceType=2;
    entry->MemoryPool=0;
    if (!g_HeadlessRendering && !entry->Surface->InitialiseAsDepthBuffer(dimensions,format,multisample,true)) {
        FreeResourceEntry(index);
        return -1;
    }
    return index;
}