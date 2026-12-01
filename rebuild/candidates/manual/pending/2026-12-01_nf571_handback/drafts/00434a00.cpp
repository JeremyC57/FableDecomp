// CDisplayEngine::GetLetterBoxStrength() const -- forwards to the letter-box fade's CFadeInFadeOutBase::GetFadeInOutAlpha (the CLetterBoxModeInfo member at +0x70)
// Leaf: ?GetLetterBoxStrength@CDisplayEngine@@QBEMXZ
// Retail: Fable.exe @ 0x00434A00, 9 bytes: `add ecx,70h ; call 0x004348D0 ; ret` (catalog label "_Cons_val<...>" is wrong).
// Evidence: the only caller, CDrawLetterBoxBlackBars::Draw (0x00644677), calls the sibling 0x004349F0
// (`fld [ecx+8Ch]`, the letter box Ratio) and this function on the same CDisplayEngine; 0x004349D0 (EndLetterBox)
// tests the same +0x70 Active byte. PDB: CDisplayEngine::LetterBox is a CLetterBoxModeInfo (32 bytes) at +0x70,
// a CFadeInFadeOutBase (28 bytes) followed by float Ratio. Callee 0x004348D0 CFadeInFadeOutBase::GetFadeInOutAlpha.
// Shape: the result goes through a named float local: VC7.1 then emits `call ; ret` (returning the call
// expression directly gives a tail `jmp`).
// Header port (NF571, 2026-12-01; one-binder closure, NF524 port_onto_header / R522-7): the stand-ins CDisplayEngine_Methods /
//   CFadeInFadeOutBase_Methods / the row-local CLetterBoxModeInfo replaced by the shared engine/CDisplayEngine.h, as the sibling rows
//   0x004349F0 / 0x004349D0 (NF548): the FableWin.pdb declaration ?GetLetterBoxStrength@CDisplayEngine@@QBEMXZ under
//   FABLE_RETAIL_DRAW_LETTERBOX_PASS29 (the opt-in of the landed caller 0x00644677, which the table binds to this address), the typed
//   LetterBox of FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY, and the out-of-line Ego_r.pdb / FableWin.pdb declaration
//   ?GetFadeInOutAlpha@CFadeInFadeOutBase@@QBEMXZ (0x004348D0, the target's self) under FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS (its
//   Open declaration takes a CRGBColour, so engine/CRGBColour.h comes first). Was ?GetLetterBoxAlpha@CDisplayEngine_Methods@@QBEMXZ
//   calling ?GetFadeInOutAlpha@CFadeInFadeOutBase_Methods@@QBEMXZ.
#define FABLE_RETAIL_DRAW_LETTERBOX_PASS29
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#include "engine/CRGBColour.h"
#include "engine/CDisplayEngine.h"

float CDisplayEngine::GetLetterBoxStrength() const
{
    float alpha = LetterBox.GetFadeInOutAlpha();
    return alpha;
}
