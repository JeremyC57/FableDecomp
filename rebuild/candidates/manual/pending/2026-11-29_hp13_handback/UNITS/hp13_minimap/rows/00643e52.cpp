// NPlayerGui::CDrawMiniMap::GetRingAlpha() const -- the minimap ring's alpha: while the map fades in (FadeInOut active and not closing) the
//   inverse of the screen-position fade's alpha, else the map fade's own alpha, scaled to 0..255
// Leaf: ?GetRingAlpha@CDrawMiniMap@NPlayerGui@@QBEEXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00643E52, size-optimised TU. Names: Ego_r.pdb 0x00686D3C + FableWin.pdb 0x020E09B3 (both QBEEXZ); the
//   callee 0x004348D0 ?GetFadeInOutAlpha@CFadeInFadeOutBase@@QBEMXZ (engine/CFadeInFadeOutBase.h DECLS) and the __ftol helper the
//   float -> int casts emit; the retail operand uses the pooled 255.0f literal.
// Layout: engine/CDrawMiniMap.h retail class (FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS): FadeInOut +0x100 (its Active +0x100, Closing +0x10c)
//   and ScreenPosFadeInOut +0x138, both CFadeInFadeOutBase (opaque storage in the header).
// HP13 (2026-11-29, RHP12-3 / HP12 NAME_FIXES): was the free __fastcall stand-in ?GetRingAlpha@@YIEPAD@Z over a char* self; the member is
//   declared under FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP13_DECLS.
#pragma optimize("s",on)
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP13_DECLS
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#include "engine/CRGBColour.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CDrawMiniMap.h"

namespace NPlayerGui {

unsigned char CDrawMiniMap::GetRingAlpha() const
{
    if (!reinterpret_cast<const CFadeInFadeOutBase*>(FadeInOut)->Closing && reinterpret_cast<const CFadeInFadeOutBase*>(FadeInOut)->Active) {
        int v = (int)(reinterpret_cast<const CFadeInFadeOutBase*>(ScreenPosFadeInOut)->GetFadeInOutAlpha() * 255.0f);
        return (unsigned char)(0xff - v);
    }
    return (unsigned char)(int)(reinterpret_cast<const CFadeInFadeOutBase*>(FadeInOut)->GetFadeInOutAlpha() * 255.0f);
}
}
