// CSurface::GetHeight() const -- the surface's height (GetDimensions().Y), the out-of-line copy of the header inline
// Leaf: ?GetHeight@CSurface@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00415BF0, thiscall, plain `ret`: `sub esp,8 ; lea eax,[esp] ; push eax ;
//   call 0x009F2F90 ; mov eax,[eax+4] ; add esp,8`.
// Name (agentNF20, 2026-11-11): Ego_r.pdb + FableWin.pdb ?GetHeight@CSurface@@QBEKXZ; it calls ?GetDimensions@CSurface@@QBE?AVC2DExtentsI@@XZ
//   0x009F2F90 (was the stand-in T::GetRect / Get). engine/CSurface.h: FABLE_RETAIL_CSURFACE_BITMAP +
//   opt-in FABLE_RETAIL_CSURFACE_SIZE_OUTOFLINE (declaration only).
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_SIZE_OUTOFLINE
#include "engine/C2DExtentsI.h"
#include "engine/CSurface.h"

inline unsigned long CSurface::GetHeight() const
{
    return GetDimensions().Y;
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
typedef unsigned long (CSurface::*FunctionPtr)() const;
FunctionPtr AddressOfFunction() { return &CSurface::GetHeight; }
}
