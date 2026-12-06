// NUISystem::CComponent::ResetState() -- snap position, zoom and colour back to the current state's values and clear the timers
// Leaf: ?ResetState@CComponent@NUISystem@@UAEXXZ
// Retail 0x0052E6B0. CComponent vftable slot 41 (Ego_r + FableWin). Calls: GetCurrentState (slot 50, +0xC8), SetPosition (slot 15,
// +0x3C) with the state's Position (+0x08), SetZoom (slot 11, +0x2C) with Zoom (+0x10), SetColour (slot 13, +0x34) with Colour
// (+0x18); then ZoomTimeElapsed (+0xA0), PositionTimeElapsed (+0x98), ColourTimeElapsed (+0xA8) and Time (+0x30) are zeroed.
// PRIORITY def20 (DEF19): was the free stand-in `CComponent_ResetState(CComponent*)` (__fastcall) over a row-local slot model; now
// the shared engine/NUISystem_CComponent.h and engine/NUISystem_CUIState.h.
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CUIState.h"
void NUISystem::CComponent::ResetState()
{
    NUISystem::CUIState* state = GetCurrentState();
    SetPosition(state->Position);
    SetZoom(state->Zoom);
    SetColour(state->Colour);
    ZoomTimeElapsed = 0.0f;
    PositionTimeElapsed = 0.0f;
    ColourTimeElapsed = 0.0f;
    Time = 0.0f;
}
