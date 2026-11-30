// CEngineWeatherRenderer::AddWeatherMask(const CWeatherMask& mask, unsigned long unused) -- copy the 92-byte mask into the ring slot CurrentMask and advance the slot index modulo 3
// Leaf: ?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z (the unused second argument is an
//   unsigned long), the spelling the landed 0x00BB6B50 binds here; engine/CEngineWeatherRenderer.h declares no AddWeatherMask, so the
//   row-local model is respelled (was ?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@J@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B50C80, length 59 bytes.
// Callees: none. Shape: the slot address is `CurrentMask * 0x5c + this + 0x66c` (imul by the element size, lea with the array base), the
// POD mask is copied with `rep movsd` (23 words), then CurrentMask is re-read, incremented and reduced with a signed `idiv` by 3 (the
// remainder in edx is stored). `ret 8`: the second dword argument is never read. Layout from engine/CEngineWeatherRenderer.h
// (WeatherMaskList +0x66c = CWeatherMask[3], CurrentMask +0x780) and the CWeatherMask PDB record (bounding sphere, box, inverse
// transform, scale: 92 bytes).
class CWeatherMask { public:                              // 92 bytes, PDB: BSphere +0, BBox +0x10, InvTransform +0x28, Scale +0x58
    float BSphere[4];
    float BBox[6];
    float InvTransform[12];
    float Scale;
};

class CEngineWeatherRenderer { public:
    unsigned char _pad0[0x66c];
    CWeatherMask  WeatherMaskList[3];              // +0x66c
    long          CurrentMask;                     // +0x780
    void AddWeatherMask(const CWeatherMask& mask, unsigned long unused);
};

inline void CEngineWeatherRenderer::AddWeatherMask(const CWeatherMask& mask, unsigned long unused)
{
    WeatherMaskList[CurrentMask] = mask;
    CurrentMask = (CurrentMask + 1) % 3;
}

namespace {
// Fidelity: scaffolding, not retail (NF540; the NF535-1 / NF537-3 form): 0x00BB6B50 emits a pick-any copy of this member (EQ at
//   0x00B50C80), so this row defines it `inline` too and this internal, never-called use emits the leaf as a pick-any COMDAT: the copies
//   are one symbol at link. That retail compiled it as an inline member is not proven (DEBT).
#pragma inline_depth(0)
void UseAddWeatherMask(CEngineWeatherRenderer& renderer, const CWeatherMask& mask)
{
    renderer.AddWeatherMask(mask, 0);
}
#pragma inline_depth()
}
