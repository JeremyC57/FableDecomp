// NUISystem::CChangingStateComponent::Update(float deltaTime) -- per-frame update of a front-end component that animates between UI states:
//   advance the state machine, apply the target state's reset flags to the parent colour / position / zoom, run the base component update,
//   and settle the state change when nothing changed
// Leaf: ?Update@CChangingStateComponent@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052C7E0, length 140 bytes (`ret 4`). Ego_r.pdb + FableWin.pdb
//   ?Update@CChangingStateComponent@NUISystem@@UAEXM@Z (slot 1 override; reloc_bindings already binds it here, witness 0x00541020).
// Callees: virtual ChangedState (slot 49, +0xC4), GetState(unsigned long) (slot 135, +0x21C), UpdateStateChange (slot 136, +0x220);
//   the base NUISystem::CComponent::Update(float) 0x00531EC0 called directly (its self ?Update@CComponent@NUISystem@@UAEXM@Z).
// PRIORITY def22 (DEF22, BRIEF_DEF22 scope 2: the 0x00531EC0 slot-1 conflict): was a row-local QAE model whose base call bound the
//   stand-in ?Update@CComponent@NUISystem@@QAEXM@Z to 0x00531EC0; now the shared engine/NUISystem_CChangingStateComponent.h. Layout: the
//   header's retail offsets (Name +0x20 = Ego_r +0x24, the 12-byte retail map) put the three stores on ParentColour +0x90, ParentPosition
//   +0x4C and ParentZoom +0x74 (the old model named them by the Ego_r offsets: TargetColour / InitialPosition / InitialZoom).
// Shape: the three flag tests re-read the state's first byte each time; the colour bytes are stored through one register, the position Y
//   first, the zoom through one eax load (chained `X = Y = 1.0f`).
#include "engine/NUISystem_CChangingStateComponent.h"
#include "engine/NUISystem_CUIState.h"
void NUISystem::CChangingStateComponent::Update(float deltaTime)
{
    PreviousUpdateChanged = ChangedState();
    NUISystem::CUIState* state = GetState(TargetState);
    if (state) {
        if (state->StateChangeFlag & 0x10) {
            ParentColour.B = 0xff;
            ParentColour.G = 0xff;
            ParentColour.R = 0xff;
            ParentColour.A = 0xff;
        }
        if (state->StateChangeFlag & 0x20) {
            ParentPosition.Y = 0.0f;
            ParentPosition.X = 0.0f;
        }
        if (state->StateChangeFlag & 0x40)
            ParentZoom.X = ParentZoom.Y = 1.0f;
    }
    CComponent::Update(deltaTime);
    if (!PreviousUpdateChanged)
        UpdateStateChange();
}
