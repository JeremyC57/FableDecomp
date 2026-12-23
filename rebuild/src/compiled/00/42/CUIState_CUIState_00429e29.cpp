//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NUISystem::CUIState::NUISystem::CUIState(const NUISystem::CUIState& other) -- copy constructor: the change flag/type, position and zoom words, the colour through CRGBColour's component-wise copy, the update time and the linear-change flag
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00429E29, length 97 bytes, `ret 4`; frame-pointer size TU
//   (`push ebp ; mov ebp,esp ; push ecx`): `optimize("y",off)` + `("s",on)`. No callees.
//   Layout (Ego_r.pdb NUISystem::CUIState, 0x24 bytes): StateChangeFlag +0x00, StateChangeType +0x04, Position (C2DVector) +0x08,
//   Zoom +0x10, Colour (CRGBColour, D3DCOLOR byte order B,G,R,A) +0x18, UpdateTime +0x1c, LinearChange +0x20.
//   Shape: CRGBColour's user copy ctor forwards the four components to an inline Set(r, g, b, a): the arguments load
//   right to left (A, B, G, R -- G is parked in the top byte of the consumed argument slot, B in the frame word) and
//   the body stores R, G, B, A (+2/+1/+0/+3); both are `__forceinline` (the size TU emits them out of line otherwise).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/00429e29 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??0CUIState@NUISystem@@QAE@ABV01@@Z
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#pragma optimize("y",off)
#pragma optimize("s",on)
#include "engine/NUISystem_CUIState.h"
namespace NUISystem {
inline CUIState::CUIState(const CUIState& other)
    : StateChangeFlag(other.StateChangeFlag), StateChangeType(other.StateChangeType), Position(other.Position),
      Zoom(other.Zoom), Colour(other.Colour), UpdateTime(other.UpdateTime), LinearChange(other.LinearChange)
{
}
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(class NUISystem::CUIState const & a0) { return new NUISystem::CUIState(a0); }
#pragma inline_depth()
}
