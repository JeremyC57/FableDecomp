// CTCHeroSpecialMovement::IsAvailableForSprint() const -- sprinting is allowed while a sprint still has frames left, or when enough frames have recharged for a new one
// Leaf: ?IsAvailableForSprint@CTCHeroSpecialMovement@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E0700, 69 bytes (+11 int3 padding).
// Name: Ego_r.pdb and FableWin.pdb.
// Globals: CMainGameComponent::ConstantFPS @ 0x01375550 (15), NGlobalConsole::EnableHeroSprint @ 0x013B86C5 (Ego_d.pdb), 0.0f @ 0x0122DEDC.
//
// Shape: the minimum frames (`fild fps ; fmul def+2Ch`) are computed into the one-word float frame BEFORE the global
// flag test (a named float local initialised first); `fld ; fcomp ; fnstsw ; test ah,41h ; je` is the ordered `>`
// (true path), `jne` its negation; the two exits share `mov al,1` / `xor al,al` tails.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROSPECIALMOVEMENTDEF
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_ISAVAILABLEFORSPRINT
#include "fable_string.h"
#include "engine/CHeroSpecialMovementDef.h"
#include "engine/CMainGameComponent.h"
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
