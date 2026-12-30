// CTCHeroSpecialMovement::IsAvailableForSprint() const -- sprinting is allowed while a sprint still has frames left, or when enough frames have recharged for a new one
// Leaf: ?IsAvailableForSprint@CTCHeroSpecialMovement@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E0700, 69 bytes (+11 int3 padding).
// Shape: the minimum frames (`fild fps ; fmul def+2Ch`) are computed into the one-word float frame before the global flag test; `fld ; fcomp ; fnstsw ;
// test ah,41h ; je` is the ordered `>` (true path), `jne` its negation; the two exits share `mov al,1` / `xor al,al` tails.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CHEROSPECIALMOVEMENTDEF
#define FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_ISAVAILABLEFORSPRINT_ONE
#include "engine/CMainGameComponent.h"
#include "engine/CHeroSpecialMovementDef.h"
#include "engine/CTCHeroSpecialMovement.h"

namespace NGlobalConsole { extern bool EnableHeroSprint; }   // 0x013B86C5 (Ego_d)

bool CTCHeroSpecialMovement::IsAvailableForSprint() const
{
    float minimumFrames = CMainGameComponent::GetConstantFPS() * PHeroSpecialMovementDef->MinimumNumberOfSecondsLeftToBeAllowedToSprint;
    if (!NGlobalConsole::EnableHeroSprint)
        return false;
    if (Sprinting && SprintFramesRemaining > 0.0f)
        return true;
    if (SprintFramesRemaining > minimumFrames)
        return true;
    return false;
}
