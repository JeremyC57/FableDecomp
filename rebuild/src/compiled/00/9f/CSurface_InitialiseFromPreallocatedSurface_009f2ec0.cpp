// CSurface::InitialiseFromPreallocatedSurface(IDirect3DSurface9* surface, bool addRef) -- release the current Direct3D surface (Uninitialise, inlined), adopt the given COM surface, record the allocation source as 1 when a surface was given (0 for null), and AddRef it when the caller asks
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2EC0, length 65 bytes.
// Callees: IDirect3DSurface9::Release (COM slot 2) / AddRef (slot 1), `this` pushed.
// Shape: the inlined Uninitialise (0x009F2E20), then both arguments loaded together, `xor edx,edx ; test eax,eax ;
// setne dl` for `surface != 0` stored as the source word, `pop esi` before the flag branch, and the AddRef on the
// ARGUMENT register with no null test (`if (addRef) surface->AddRef();`), `ret 8`.
// Leaf: ?InitialiseFromPreallocatedSurface@CSurface@@QAEXPAUIDirect3DSurface9@@_N@Z
// Name (NF531, 2026-11-30, PLAN2 P4 E2): the self moves from the row-local scope CSurface_Methods (a derived view of the header class) to
//   the header class CSurface itself, whose declaration gives the PDB spelling ?InitialiseFromPreallocatedSurface@CSurface@@QAEXPAUIDirect3DSurface9@@_N@Z; body unchanged.
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PREALLOCATED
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


void CSurface::InitialiseFromPreallocatedSurface(IDirect3DSurface9* surface, bool addRef)
{
    Uninitialise();
    PD3DSurface = surface;
    AllocationSource = surface != 0;
    if (addRef)
        surface->AddRef();
}