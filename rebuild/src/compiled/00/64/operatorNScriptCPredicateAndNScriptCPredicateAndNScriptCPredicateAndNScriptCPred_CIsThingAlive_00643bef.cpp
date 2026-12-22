// NPlayerGui::GFToScreen(const C2DBoxF&) -- the box in screen coordinates: on PC the same box, returned by value
// Leaf: ?GFToScreen@NPlayerGui@@YI?AVC2DBoxF@@ABV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00643BEF, 13 bytes, __fastcall, hidden result in ecx, box in edx.
// Both PDBs name it; it sits between GFToScreen(const C2DVector&) 0x00643BE2 and GFToScreenScaled 0x00643BFC.
// Callee: the C2DBoxF copy constructor 0x0041A7C0, out of line here (declared only).
// Form: the shared header's inline body, so this home is the same pick-any COMDAT that the HUD drawers emit.
#define FABLE_RETAIL_C2DBOXF_COPY_OUTOFLINE
#define FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23
#include "engine/C2DBoxF.h"
#include "engine/NPlayerGui_Graphics.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline function's pick-any COMDAT; never called)
typedef C2DBoxF (FABLE_FASTCALL *GFToScreenPtr)(const C2DBoxF&);
GFToScreenPtr AddressOfGFToScreen() { return &NPlayerGui::GFToScreen; }
}
