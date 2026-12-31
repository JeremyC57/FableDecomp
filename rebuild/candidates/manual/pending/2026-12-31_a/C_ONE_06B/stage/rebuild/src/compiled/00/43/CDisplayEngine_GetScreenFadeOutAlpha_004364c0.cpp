// CDisplayEngine::GetScreenFadeOutAlpha() const -- the screen fade's current alpha as a 0..255 byte
// Leaf: ?GetScreenFadeOutAlpha@CDisplayEngine@@QBEEXZ
// Retail: Fable.exe @ 0x004364C0, 22 bytes: `add ecx,0BCh ; call 0x004348D0 ; fmul [255.0f] ; jmp __ftol2`. Catalog label
// "std::_Dest_val<...CMusicManager...>" is wrong. Ego_r.pdb ?GetScreenFadeOutAlpha@CDisplayEngine@@QBEEXZ (returns unsigned
// char); CDisplayEngine::ScreenFadeOutInfo is the CFadeInFadeOutBase at +0xbc; callee 0x004348D0 is
// CFadeInFadeOutBase::GetFadeInOutAlpha (as in 0x00434A00). Only caller CDrawScreenFade::Draw 0x00649715 stores al into
// the fade colour's alpha byte. 0x01230014 is 255.0f.
// The body is the inline one of engine/CDisplayEngine.h (display_engine.hpp line 119 in FableWin.pdb). Retail expands it at 0x004393A0..0x004393B0
//   and calls this copy at 0x00649715. GetFadeInOutAlpha 0x004348D0 is the inline one of engine/CFadeInFadeOutBase.h; its copy here equals its home.
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CDISPLAYENGINE_ISSCREENFULLYFADEDOUT
#define FABLE_RETAIL_CFADEINFADEOUTBASE_FADE
extern const float DELTA_NOTIONAL_ZERO;
#include "engine/CRGBColour.h"
#include "engine/CDisplayEngine.h"
#include "engine/CFadeInFadeOutBase.h"

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the inline function of the class as the pick-any copy that its callers have. Internal to this unit; never called.
typedef unsigned char (CDisplayEngine::*FunctionPtr)() const;
FunctionPtr AddressOfFunction() { return &CDisplayEngine::GetScreenFadeOutAlpha; }
}
