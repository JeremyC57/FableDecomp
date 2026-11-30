// CSurface::Uninitialise() -- release the Direct3D surface (COM Release), then clear the surface pointer and the allocation source
// Leaf: ?Uninitialise@CSurface@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F2E20 (null test, IDirect3DSurface9::Release, two zero stores).
// Option S owner (HP12, 2026-11-29; R496-1, brief item 3): one retail object slice, one TU. This file holds the TU's bodies in retail
//   address order: Uninitialise 0x009F2E20 (strong, out of line) and operator= 0x009F2E70, which VC7.1 auto-inlines Uninitialise into
//   (/Ob2, same TU), as retail does. 0x009F2E70 is a thin row that includes this file. The Swizzle twins 0x009F2E40 / 0x009F2E50 between
//   them stay their own rows (empty bodies).
// Model: engine/CSurface.h's retail branch (FABLE_RETAIL_CSURFACE; Ego_r.pdb: vptr +0, PD3DSurface +4, AllocationSource +8,
//   PAllocatedMemory +0xc) with FABLE_RETAIL_CSURFACE_ASSIGN (operator= 0x009F2E70, Ego_r.pdb + FableWin.pdb ??4CSurface@@QAEAAV0@ABV0@@Z).
//   Was a local `class CSurface` (vtable00 / resource04 / resourceState08) and, in 0x009F2E70, a stand-in CSurface_Methods.
// NF535 (2026-11-30; RHP5-9 EQ branch, NF531-3): Uninitialise is the header's inline body (FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26,
//   the form the rows that inline it, 0x009F2EC0 / 0x009F2F10, use), and this owner emits it as a pick-any COMDAT through the scaffolding
//   below instead of a strong out-of-line copy: retail keeps the out-of-line copy here and inlines it into operator= and those rows, so
//   the copies are one symbol at link (0 duplicates added). operator= still inlines it.
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_ASSIGN
#define FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26
#include "rebuild_abi.h"   // FABLE_STATIC_ASSERT_AT (the PASS26 branch asserts its layout), as 0x009F2EC0 includes it

// The COM surface (completes the header's forward declaration before the include: the header's inline Uninitialise calls Release): the
//   IUnknown slots.
struct IDirect3DSurface9 {
    virtual long __stdcall QueryInterface(const void* iid, void** object);   // slot 0
    virtual unsigned long __stdcall AddRef();                                // slot 1 (+0x04)
    virtual unsigned long __stdcall Release();                               // slot 2 (+0x08)
};
#include "engine/CSurface.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the header's inline Uninitialise, compiled with inline expansion
//   off, so this object emits ?Uninitialise@CSurface@@QAEXXZ as a pick-any COMDAT (an anonymous-namespace function; the HP1 0x00430370 inline_depth form without a local class). Internal to this TU.
#pragma inline_depth(0)
void UseUninitialise(CSurface& surface)
{
    surface.Uninitialise();
}
#pragma inline_depth()
}

// CSurface::operator=(const CSurface& other) -- release the current Direct3D surface (Uninitialise, inlined), then share the other
//   surface's COM surface and allocation source, copy the allocated-memory pointer when the source owns one (AllocationSource 2),
//   AddRef the shared surface and return *this (retail 0x009F2E70, 76 bytes, `ret 4`; the copy as in the copy constructor 0x009F2D60).
CSurface& CSurface::operator=(const CSurface& other)
{
    Uninitialise();
    PD3DSurface = other.PD3DSurface;
    AllocationSource = other.AllocationSource;
    if (AllocationSource == 2)
        PAllocatedMemory = other.PAllocatedMemory;
    if (PD3DSurface)
        PD3DSurface->AddRef();
    return *this;
}
