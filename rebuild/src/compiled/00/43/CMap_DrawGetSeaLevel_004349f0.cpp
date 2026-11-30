// CDisplayEngine::GetLetterBoxRatio() const -- the letter-box ratio (LetterBox +0x70, CLetterBoxModeInfo::Ratio +0x1C)
// Leaf: ?GetLetterBoxRatio@CDisplayEngine@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004349F0: fld dword ptr [ecx+8Ch] ; ret.
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the stand-in T::Get replaced by the shared
//   engine/CDisplayEngine.h: the FableWin declaration under FABLE_RETAIL_DRAW_LETTERBOX_PASS29 (the opt-in of the landed caller
//   0x00644677) and the typed LetterBox of FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY (the landed 0x00435530's opt-in; engine/
//   CLetterBoxModeInfo.h documents this read: +0x70 + Ratio +0x1C = +0x8C). Defined on the real class in the FableWin.pdb spelling
//   ?GetLetterBoxRatio@CDisplayEngine@@QBEMXZ, which the table already binds to this address (witness 0x00644677). Was ?Get@T@@QAEMXZ.
#define FABLE_RETAIL_DRAW_LETTERBOX_PASS29
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY
#include "engine/CDisplayEngine.h"
float CDisplayEngine::GetLetterBoxRatio() const
{
    return LetterBox.Ratio;
}
