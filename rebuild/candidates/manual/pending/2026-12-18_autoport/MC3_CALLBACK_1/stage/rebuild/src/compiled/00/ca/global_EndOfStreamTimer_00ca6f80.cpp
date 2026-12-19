// EndOfStreamTimer(UINT uID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2) -- the DirectShow BaseClasses (renbase.cpp) multimedia-timer
//   callback: dwUser is the renderer, whose TimerCallback delivers the deferred end of stream
// Leaf: ?EndOfStreamTimer@@YGXIIKKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA6F80, 12 bytes, `mov ecx,[esp+0Ch] ; call 0x00CA4C60 ; ret 14h` (`CALLBACK` = `__stdcall`).
// New manifest row (missing-code inventory, kit MC3_CALLBACK_1): no manifest line held it; the landed CBaseRenderer::SendEndOfStream 0x00CA6F90
//   passes it to timeSetEvent (CompatibleTimeSetEvent 0x00CB0C10) with `this` as dwUser. Name: the DirectShow SDK renbase.cpp function, the
//   spelling the landed callers bind (descriptive: one source, the SDK; no PDB names it). Class model: engine/CBaseVideoRenderer.h with the
//   add-only opt-in FABLE_RETAIL_CBASERENDERER_TIMERCALLBACK declaring the public member TimerCallback.
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_CBASEVIDEORENDERER_OVERRIDES
#define FABLE_RETAIL_CBASERENDERER_TIMERCALLBACK
#include "engine/CBaseVideoRenderer.h"

void __stdcall EndOfStreamTimer(unsigned int uID, unsigned int uMsg, unsigned long dwUser, unsigned long dw1, unsigned long dw2)
{
    CBaseRenderer* pRenderer = (CBaseRenderer*)dwUser;
    pRenderer->TimerCallback();
}
