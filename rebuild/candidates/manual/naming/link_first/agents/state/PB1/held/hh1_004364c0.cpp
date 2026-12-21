// CDisplayEngine::GetScreenFadeOutAlpha() const -- the screen fade's current alpha as a 0..255 byte
// Leaf: ?GetScreenFadeOutAlpha@CDisplayEngine@@QBEEXZ
// Name fix (PB1, kit PB1_HDRHOME_1): self respelt from the row-local stand-in ?GetScreenFadeOutAlpha@CDisplayEngine_Methods@@QBEEXZ to the
//   FableWin.pdb spelling (one PDB) ?GetScreenFadeOutAlpha@CDisplayEngine@@QBEEXZ that the landed caller 0x006495A8 already binds. The body
//   is engine/CDisplayEngine.h's inline GetScreenFadeOutAlpha (ISSCREENFULLYFADEDOUT + FADE branch), emitted here as the pick-any COMDAT
//   through the address-of helper (rule-3 inline + address-of home; retail 0x004364C0 is an out-of-line COMDAT in the display-engine run).
//   Its copy in the landed 0x00435530 object is comdat_cmp IDENTICAL; the local CDisplayEngine_Methods model is gone.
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
#define FABLE_RETAIL_CDISPLAYENGINE_ISSCREENFULLYFADEDOUT
#define FABLE_RETAIL_CFADEINFADEOUTBASE_FADE
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "engine/CDisplayEngine.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline CDisplayEngine::GetScreenFadeOutAlpha so this object emits it out of
// line as a pick-any COMDAT (retail 0x004364C0 is that out-of-line copy). Internal to this TU; never called.
unsigned char (CDisplayEngine::* ReferenceGetScreenFadeOutAlpha())() const
{
    return &CDisplayEngine::GetScreenFadeOutAlpha;
}
}