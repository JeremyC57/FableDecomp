// CDisplayEngine::EndLetterBoxMode() -- when the letter box is active, start closing it (Opening = false, Closing = true)
// Leaf: ?EndLetterBoxMode@CDisplayEngine@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004349D0: tests LetterBox.Active (+0x70), then stores Opening (+0x7D) = 0 and Closing (+0x7C) = 1.
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the stand-in T::Deactivate replaced by the shared
//   engine/CDisplayEngine.h: the Ego_r.pdb / FableWin.pdb declaration under FABLE_RETAIL_CDISPLAYENGINE_ENDLETTERBOXMODE (the opt-in of
//   the landed caller 0x006E7290) and the typed LetterBox (CLetterBoxModeInfo : CFadeInFadeOutBase) of
//   FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY (the landed 0x00435530's opt-in), read through the header's inline IsLetterBoxMode.
//   Defined on the real class in the PDB spelling ?EndLetterBoxMode@CDisplayEngine@@QAEXXZ, which the table already binds to this
//   address (witness 0x006E7290). Was ?Deactivate@T@@QAEXXZ.
#define FABLE_RETAIL_CDISPLAYENGINE_ENDLETTERBOXMODE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY
#include "engine/CDisplayEngine.h"
void CDisplayEngine::EndLetterBoxMode()
{
    if (IsLetterBoxMode()) {
        LetterBox.Opening = false;
        LetterBox.Closing = true;
    }
}
