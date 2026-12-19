// CDisplayEngine::IsInitialFadeActive() const -- returns InitialFadeActive (+0xEC).
// Leaf: ?IsInitialFadeActive@CDisplayEngine@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004349E0, 7 bytes, thiscall: `mov al,[ecx+0ECh] ; ret`.
// Name evidence: Ego_r.pdb 0x004467D0 + FableWin.pdb 0x01ADC5C0 (debug\display_engine.obj) ?IsInitialFadeActive@CDisplayEngine@@QBE_NXZ.
//   Was the stand-in `Get` (a made-up T view).
// TU (rule 3 shape): the accessor is the in-class inline body of engine/CDisplayEngine.h (FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY), which
//   retail expands in CDisplayEngine::DoRender 0x00435530 (whose landed row emits the identical pick-any copy); this row emits that same
//   pick-any copy, so the copy meets a pick-any home (no LNK2005).
#define FABLE_RETAIL_CDISPLAYENGINE_DORENDER
#define FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY
#include "engine/CDisplayEngine.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the header's inline accessor (the leaf only), so this object emits it as a
// pick-any COMDAT. The helper is internal to this TU (?A0x... namespace) and unreferenced.
typedef bool (CDisplayEngine::*IsInitialFadeActiveMember)() const;
IsInitialFadeActiveMember ReferenceIsInitialFadeActive()
{
    return &CDisplayEngine::IsInitialFadeActive;
}
}
