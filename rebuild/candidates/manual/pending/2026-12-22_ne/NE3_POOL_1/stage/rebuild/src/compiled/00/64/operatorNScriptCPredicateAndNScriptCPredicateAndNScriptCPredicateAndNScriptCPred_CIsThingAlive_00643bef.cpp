// NPlayerGui::GFToScreen(const C2DBoxF&) -- the box in screen coordinates: on PC the same box, returned by value
// Leaf: ?GFToScreen@NPlayerGui@@YI?AVC2DBoxF@@ABV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00643BEF, 14 bytes, __fastcall, hidden result in ecx, box in edx.
// Both PDBs name it; it sits between GFToScreen(const C2DVector&) 0x00643BE2 and GFToScreenScaled 0x00643BFC.
// Callee: the C2DBoxF copy constructor 0x0041A7C0, out of line here (declared only).
#define FABLE_RETAIL_C2DBOXF_COPY_OUTOFLINE
#include "engine/C2DBoxF.h"
namespace NPlayerGui { C2DBoxF __fastcall GFToScreen(const C2DBoxF& box); }

C2DBoxF __fastcall NPlayerGui::GFToScreen(const C2DBoxF& box)
{
    return box;
}
