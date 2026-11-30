// CSurface::GetByteLength() -- size of the surface's pixel data in bytes: one GetDesc for the dimensions, the pixel format (GetPixelFormat, inlined) for the bits per pixel, then depth * Width * Height / 8
// Leaf: ?GetByteLength@CSurface@@QBEKXZ
// NF552 (2026-11-30; F549-3, item 3): the TU-mate GetPixelFormat below is a plain inline (0x009F40A0's HP6 form), not a second strong
//   definition of ?GetPixelFormat@CSurface@@QBE?AVCPixelFormat@@XZ: 0x009F2F60 now owns that self strong (NF549-2). Any copy this object
//   still emits is a pick-any COMDAT, EQ at 0x009F2F60 (pk); the leaf is unchanged.
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2FC0, length 75 bytes.
// Callees: IDirect3DSurface9::GetDesc (COM slot 12, `call [ecx+30h]`) twice, CPixelFormat::CPixelFormat(D3DFORMAT)
// @ 0x009E3830, CPixelFormat::GetColourDepth @ 0x009E3820.
// Shape: a 0x44-byte frame = the CPixelFormat temporary (+0), this function's D3DSURFACE_DESC (+4) and the
// inlined GetPixelFormat's own description (+0x24); the depth is multiplied straight from the frame by Height
// then Width (`imul eax,[esp+24h] ; imul eax,[esp+20h]`) and `shr eax,3` (unsigned). GetPixelFormat
// (0x009F2F60) is defined in the same TU and auto-inlined (/Ob2), as in retail.
// Model: engine/CSurface.h retail class (+4 PD3DSurface; FABLE_RETAIL_CSURFACE_PIXELFORMAT + _GETBYTELENGTH declare both members).
// Name (agentNF32, 2026-11-12): Ego_r.pdb 0x00B46CA0 + FableWin.pdb 0x030C5F90 ?GetByteLength@CSurface@@QBEKXZ; the landed 0x009FDCB0 binds this
//   address under that symbol (rebuild/oracles/reloc_bindings.tsv). Was the stand-in CSurface_Methods.
enum _D3DFORMAT { D3DFMT_UNKNOWN = 0, D3DFMT_A8R8G8B8 = 21, D3DFMT_D24S8 = 75, D3DFMT_DXT1 = 0x31545844, D3DFMT_DXT3 = 0x33545844, D3DFMT_DXT5 = 0x35545844, D3DFMT_FORCE_DWORD = 0x7fffffff };   // naming wave 25: the D3D format enum (Initialise takes it)

struct D3DSURFACE_DESC_Local {                     // D3DSURFACE_DESC, 0x20 bytes
    _D3DFORMAT Format;                          // +0x00 D3DFORMAT
    unsigned long Type;                            // +0x04
    unsigned long Usage;                           // +0x08
    unsigned long Pool;                            // +0x0c
    unsigned long MultiSampleType;                 // +0x10
    unsigned long MultiSampleQuality;              // +0x14
    unsigned long Width;                           // +0x18
    unsigned long Height;                          // +0x1c
};

// The COM surface (completes the header's forward declaration): IUnknown + IDirect3DResource9 slots.
struct IDirect3DSurface9 {
    virtual long __stdcall QueryInterface(const void* iid, void** object);   // slot 0
    virtual unsigned long __stdcall AddRef();                                // slot 1 (+0x04)
    virtual unsigned long __stdcall Release();                               // slot 2 (+0x08)
    virtual long __stdcall GetDevice(void** device);                         // slot 3
    virtual long __stdcall SetPrivateData(const void* guid, const void* data, unsigned long size, unsigned long flags);
    virtual long __stdcall GetPrivateData(const void* guid, void* data, unsigned long* size);
    virtual long __stdcall FreePrivateData(const void* guid);
    virtual unsigned long __stdcall SetPriority(unsigned long priority);
    virtual unsigned long __stdcall GetPriority();
    virtual void __stdcall PreLoad();
    virtual long __stdcall GetType();
    virtual long __stdcall GetContainer(const void* iid, void** container);  // slot 11
    virtual long __stdcall GetDesc(D3DSURFACE_DESC_Local* desc);             // slot 12 (+0x30)
    virtual long __stdcall LockRect(void* lockedRect, const void* rect, unsigned long flags);   // slot 13 (+0x34)
    virtual long __stdcall UnlockRect();                                     // slot 14 (+0x38)
};

// CPixelFormat with its D3DFORMAT constructor and depth queries (the engine header holds only the layout).
class CPixelFormat { public:
    long FormatIndex;                              // +0x00 (PDB CPixelFormat::FormatIndex)
    CPixelFormat(_D3DFORMAT d3dFormat) { Initialise(d3dFormat); }
    void Initialise(_D3DFORMAT d3dFormat);  // 0x009E3830 (CPixelFormat::Initialise / constructor)
    unsigned long GetByteColourDepth() const;      // 0x009E3800 (bytes per pixel)
public:
    unsigned long GetColourDepth() const;   // 0x009E3820
};

#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PIXELFORMAT
#define FABLE_RETAIL_CSURFACE_GETBYTELENGTH
#include "engine/CSurface.h"

inline CPixelFormat CSurface::GetPixelFormat() const
{
    D3DSURFACE_DESC_Local desc;
    PD3DSurface->GetDesc(&desc);
    return CPixelFormat(desc.Format);
}

unsigned long CSurface::GetByteLength() const
{
    D3DSURFACE_DESC_Local desc;
    PD3DSurface->GetDesc(&desc);
    return GetPixelFormat().GetColourDepth() * desc.Width * desc.Height / 8;
}