// CFrontendGameComponent::ChangeSelection(NGameComponentHelpers::ECursorMovement movement) -- may the cursor move now? A new direction moves at once, a held one repeats after 0.4 s, then every 0.25 s
// Leaf: ?ChangeSelection@CFrontendGameComponent@@AAE_NW4ECursorMovement@NGameComponentHelpers@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00494380.
// Name: Ego_r.pdb and FableWin.pdb (private). Constants: 0.4 @ 0x012384E0, 0.25 @ 0x012384E8 (doubles). Callee: GFGetTime 0x009E1BC0.
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CTOR_DTOR
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CHANGESELECTION
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTexture.h"
#include "engine/CGameComponent.h"
#include "engine/CFrontendGameComponent.h"
double __fastcall GFGetTime();   // 0x009E1BC0 ?GFGetTime@@YINXZ

bool CFrontendGameComponent::ChangeSelection(NGameComponentHelpers::ECursorMovement movement)
{
    if (CurrentMovement != movement) {
        StartedRepeatingMovement = false;
        TimeLastMovementHappened = GFGetTime();
        CurrentMovement = movement;
        return true;
    }
    double delay = StartedRepeatingMovement ? 0.25 : 0.4;
    if (GFGetTime() - TimeLastMovementHappened >= delay) {
        StartedRepeatingMovement = true;
        TimeLastMovementHappened = GFGetTime();
        return true;
    }
    return false;
}
