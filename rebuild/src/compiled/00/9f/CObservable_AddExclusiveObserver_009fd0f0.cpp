// CGraphicDataBank::SetUnloadFrameDelay(unsigned long delay) -- store the number of frames an unused graphic waits before it is unloaded (UnloadFrameDelay, +0x268)
// Leaf: ?SetUnloadFrameDelay@CGraphicDataBank@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD0F0, 13 bytes: mov eax,[esp+4] ; mov [ecx+268h],eax ; ret 4.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?SetUnloadFrameDelay@CGraphicDataBank@@QAEXK@Z (public), MAP P1, declared by the shared
//   header; the landed caller 0x00B2D9F0 binds this spelling here (Ego_r.pdb names the member UnloadFrameDelay; the PASS23 getter reads +0x268).
//   Was the shared stand-in ?AddExclusiveObserver@@YIXPAUS@@PAX1@Z (also defined by 0x005BC4CB, a strong duplicate).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CGraphicDataBank.h"

void CGraphicDataBank::SetUnloadFrameDelay(unsigned long delay)
{
    UnloadFrameDelay = delay;
}
