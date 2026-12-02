// CDisplayEngine::GetScreenFadeOutAlpha() const -- the screen fade's current alpha as a 0..255 byte
// Leaf: ?GetScreenFadeOutAlpha@CDisplayEngine_Methods@@QBEEXZ
// Retail: Fable.exe @ 0x004364C0, 22 bytes: `add ecx,0BCh ; call 0x004348D0 ; fmul [255.0f] ; jmp __ftol2`. Catalog label
// "std::_Dest_val<...CMusicManager...>" is wrong. Ego_r.pdb ?GetScreenFadeOutAlpha@CDisplayEngine@@QBEEXZ (returns unsigned
// char); CDisplayEngine::ScreenFadeOutInfo is the CFadeInFadeOutBase at +0xbc; callee 0x004348D0 is
// CFadeInFadeOutBase::GetFadeInOutAlpha (as in 0x00434A00). Only caller CDrawScreenFade::Draw 0x00649715 stores al into
// the fade colour's alpha byte. 0x01230014 is 255.0f.
// Callee port (wfr3 C04 u1, 2026-12-01): the stand-in CFadeInFadeOutBase_Methods is replaced by engine/CFadeInFadeOutBase.h's
//   out-of-line Ego_r.pdb / FableWin.pdb declaration ?GetFadeInOutAlpha@CFadeInFadeOutBase@@QBEMXZ (0x004348D0, the target's self)
//   under FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS (Open takes a CRGBColour, so engine/CRGBColour.h comes first) on the typed
//   ScreenFadeOutInfo of FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT, as the sibling 0x00434A00. The self keeps CDisplayEngine_Methods:
//   the header declares GetScreenFadeOutAlpha only inline under FABLE_RETAIL_CFADEINFADEOUTBASE_FADE, which excludes DECLS (header lane).
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#include "engine/CRGBColour.h"
#include "engine/CDisplayEngine.h"
#include "engine/CFadeInFadeOutBase.h"

struct CDisplayEngine_Methods : CDisplayEngine {
    unsigned char GetScreenFadeOutAlpha() const;
};

unsigned char CDisplayEngine_Methods::GetScreenFadeOutAlpha() const
{
    return (unsigned char)(ScreenFadeOutInfo.GetFadeInOutAlpha() * 255.0f);
}
