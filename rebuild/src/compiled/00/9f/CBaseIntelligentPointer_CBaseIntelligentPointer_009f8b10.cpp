// Zero the first 2 dword members and return `this`. __fastcall this=ecx.
// Leaf: ??0CRoughFrameCounter@@QAE@XZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `T` replaced by the shared header
//   engine/CRoughFrameCounter.h (declaration line 11, opt-in FABLE_RETAIL_CROUGHFRAMECOUNTER_CTOR); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?Init@T@@QAEPAU1@XZ. Fields by offset: f0 -> FrameStart, f1 -> FPS.
#define FABLE_RETAIL_CROUGHFRAMECOUNTER_CTOR
#include "engine/CRoughFrameCounter.h"
CRoughFrameCounter::CRoughFrameCounter()
{
    this->FrameStart = 0;
    this->FPS = 0;
}