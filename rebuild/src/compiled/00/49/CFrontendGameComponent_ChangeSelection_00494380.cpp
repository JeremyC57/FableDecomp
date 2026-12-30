// CFrontendGameComponent::ChangeSelection(movement) -- whether the cursor moves now: at once for a new direction, then after a first and a shorter repeat delay
// Leaf: ?ChangeSelection@CFrontendGameComponent@@AAE_NW4ECursorMovement@NGameComponentHelpers@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00494380, 143 bytes.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CTOR_DTOR
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CHANGESELECTION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CTexture.h"
#include "engine/CFrontendGameComponent.h"

double FABLE_FASTCALL GFGetTime();                          // 0x009E1BC0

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
