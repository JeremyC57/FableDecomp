// CEngine::GetScratchZBufferD24S8(long size) -- the shared D24S8 depth surface for a power-of-two size class: index = floor(log2(size)); grow the cache array when needed and create the size x size depth buffer on first use
// Leaf: ?GetScratchZBufferD24S8@CEngine@@QAEAAVCSurface@@J@Z
// Name fix (agentNF36 2026-11-16): Ego_r.pdb 0x009B0790 + FableWin.pdb 0x02CA14A0 spell it CSurface& GetScratchZBufferD24S8(long); was
//   CSurfaceNative* (the local stand-in) taking unsigned long.
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B27EE0, length 289 bytes (`ret 4`).
// Callees: CArray<CSurface*>::resize(unsigned int, const value&) @ 0x00B2AAB0, operator new @ 0x00BFEA1A, CPixelFormat::CPixelFormat
// (D3DFORMAT) @ 0x009E3830 (catalogued as CPixelFormat::Initialise), CSurface::InitialiseAsDepthBuffer(const C2DExtentsI&,
// const CPixelFormat&, ESurfaceMultisampleType, bool) @ 0x009F32A0. Vtable 0x0122F84C = CSurface (rtti-vtables.tsv).
// Layout: engine/CSurface.h (vptr, PD3DSurface +4, AllocationSource +8); the retail ScratchZBuffersD24S8 array (12-byte CArray)
// is at +0x14c (PDB CEngine +0x154: earlier containers are narrower), so `this` is modelled locally.
// Shape: the landed HighestSetBit 0x0099FDB0 inlined (full form: `or esi,-1` for 0, 31 for the top bit); the resize fill value
// and the pixel format both live in the dead `size` argument slot (size itself stays in ebx); the format is a named local
// built before the call, the extents a call temporary (built after the pushes); every element access re-reads the array.
#include "fable_compiler.h"
enum _D3DFORMAT { D3DFMT_UNKNOWN = 0, D3DFMT_A8R8G8B8 = 21, D3DFMT_D24S8 = 75, D3DFMT_DXT1 = 0x31545844, D3DFMT_DXT3 = 0x33545844, D3DFMT_DXT5 = 0x35545844, D3DFMT_FORCE_DWORD = 0x7fffffff };   // naming wave 25: the D3D format enum (Initialise takes it)
#define CPixelFormat CPixelFormatLayout
#include "engine/CPixelFormat.h"
#undef CPixelFormat
#include "rebuild_abi.h"

void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

FABLE_FORCEINLINE long HighestSetBit(unsigned long value)
{
    if (value == 0)
        return -1;
    if (value >= 0x80000000)
        return 31;
    ++value;
    long r = ((long)((1 << 16) - value) >> 31) & 16;
    r += ((long)((1 << (r + 8)) - value) >> 31) & 8;
    r += ((long)((1 << (r + 4)) - value) >> 31) & 4;
    r += ((long)((1 << (r + 2)) - value) >> 31) & 2;
    r += ((long)((1 << (r + 1)) - value) >> 31) & 1;
    return r;
}

class C2DExtentsI { public:
    long Width, Height;
    C2DExtentsI(long w, long h) : Width(w), Height(h) { }
};

class CPixelFormat : public CPixelFormatLayout { public:   // was a CPixelFormatNative stand-in
    CPixelFormat(_D3DFORMAT d3dFormat) { Initialise(d3dFormat); }
    void Initialise(_D3DFORMAT d3dFormat);   // 0x009E3830
};

// wfr3 C21 (2026-12-02): the CSurfaceNative adapter (manual vtable store through the g_CSurfaceVtable stand-in, InitialiseAsDepthBuffer
//   stand-in taking long) replaced by the retail engine/CSurface.h class (FABLE_RETAIL_CSURFACE: inline ctor, inline virtual dtor,
//   vftable 0x0122F84C) and its FABLE_RETAIL_SHADOW_BUFFERS_PASS27 declaration of Ego_r.pdb / FableWin.pdb
//   ?InitialiseAsDepthBuffer@CSurface@@QAE_NABVC2DExtentsI@@ABVCPixelFormat@@W4ESurfaceMultisampleType@@_N@Z (0x009F32A0); the
//   CRetailArray<CSurfaceNative*> stand-in replaced by the STLport vector (stlport/fable_containers.h, resize(n, value) declared only:
//   0x00B2AAB0 ?resize@?$vector@PAVCSurface@@V?$allocator@PAVCSurface@@@std@@@std@@QAEXIABQAVCSurface@@@Z, out of line).
#include "engine/ESurfaceMultisampleType.h"
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY   // the inline ~CSurface (Uninitialise in place), as the TU-mate 0x00F36D30: the gained ??_GCSurface is retail's 36-byte 0x0041C9C0
#define FABLE_RETAIL_SHADOW_BUFFERS_PASS27
#include "engine/CSurface.h"
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"

class CEngine { public:
    unsigned char                  _pad[0x14c];
    std::vector<CSurface*>         ScratchZBuffersD24S8;   // +0x14c
    CSurface& GetScratchZBufferD24S8(long size);
};

CSurface& CEngine::GetScratchZBufferD24S8(long size)
{
    unsigned long level = HighestSetBit(size);
    if (level >= ScratchZBuffersD24S8.size())
        ScratchZBuffersD24S8.resize(level + 1, 0);
    if (ScratchZBuffersD24S8[level] == 0) {
        ScratchZBuffersD24S8[level] = new CSurface;
        CPixelFormat format(D3DFMT_D24S8);           // D3DFMT_D24S8
        ScratchZBuffersD24S8[level]->InitialiseAsDepthBuffer(C2DExtentsI(size, size), format, SURFACE_MULTISAMPLE_NONE, false);
    }
    return *ScratchZBuffersD24S8[level];
}