// CSurface::InitialiseFromTextureMipmap(IDirect3DSurface9* mipmapSurface) -- release the current Direct3D surface (Uninitialise, inlined) and adopt the given texture mip-level surface without an AddRef (the caller's GetSurfaceLevel reference is taken over), marking the allocation source as 3 (texture mipmap)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2F10, length 66 bytes.
// Callees: IDirect3DSurface9::Release (COM slot 2, `this` pushed).
// Shape: the inlined Uninitialise (0x009F2E20) with its two zero stores KEPT even though the next two stores
// overwrite them, and the adopt-tail duplicated into both arms of the null test (each arm ends `pop esi ; ret 4`).
// Leaf: ?InitialiseFromTextureMipmap@CSurface@@QAEXPAUIDirect3DSurface9@@@Z
// Name (NF531, 2026-11-30, PLAN2 P4 E2): the self moves from the row-local scope CSurface_Methods (a derived view of the header class) to
//   the header class CSurface itself, whose declaration gives the PDB spelling ?InitialiseFromTextureMipmap@CSurface@@QAEXPAUIDirect3DSurface9@@@Z; body unchanged.
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP
#define FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26   // the header's inline Uninitialise (0x009F2E20 is landed strong; retail inlines it here)
#include "rebuild_abi.h"
// The COM surface (completes the header's forward declaration before the include: the header's inline Uninitialise calls Release): the IUnknown slots.
struct IDirect3DSurface9 {
    virtual long __stdcall QueryInterface(const void* iid, void** object);   // slot 0
    virtual unsigned long __stdcall AddRef();                                // slot 1 (+0x04)
    virtual unsigned long __stdcall Release();                               // slot 2 (+0x08)
};
#include "engine/CSurface.h"


// engine/CSurface.h (+4 PD3DSurface, +8 AllocationSource, +0xc PAllocatedMemory) with the methods this TU
// defines; Uninitialise (0x009F2E20) comes inline from the header (FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26), as retail inlines it.


void CSurface::InitialiseFromTextureMipmap(IDirect3DSurface9* mipmapSurface)
{
    Uninitialise();
    PD3DSurface = mipmapSurface;
    AllocationSource = 3;
}