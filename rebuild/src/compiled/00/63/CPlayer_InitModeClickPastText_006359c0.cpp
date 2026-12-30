// CPlayer::InitModeYesNoQuestion(EPlayerMode mode, CProcessedInput* input) -- entering the mode hands the mode value to the yes/no question input process, attaches it and the right-stick look-around process to the player's interface, and cancels the live player character's current mutex special ability
// Leaf: ?InitModeYesNoQuestion@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006359C0, length 142 bytes.
// Callees: each input process's virtual AddToInterface(CGamePlayerInterface*) (slot 1), CBaseIntelligentPointer::GetPItem
// @ 0x00A01B50 (three times), the component map's LowerBound @ 0x0040F020 (key 0xA7 = the special-abilities component),
// CTCSpecialAbilities::CancelCurrentMutexAbility @ 0x0072B420.
// Name: Ego_r.pdb / FableWin.pdb ?InitModeYesNoQuestion@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (private): the process at +0x144 is
//   InputProcessYesNoQuestion (+0x140 is ClickPastText); referenced only from the mode-table initialiser at 0x0121B160.
// Layout: engine/CPlayer.h (PlayerInterface +0x0C, PlayerCharacter +0x34, InputProcessYesNoQuestion +0x144,
// InputProcessRightStickLookAround +0x170), the scoped pointers under FABLE_RETAIL_PLAYER_INPUTPROCESSES.
// Shape: the character is fetched three times (null test, dead test, then the component lookup); the inlined map
// `find` takes the key by value, so its copy lands in the dead mode-argument slot.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_CTCSPECIALABILITIES_CANCELCURRENTMUTEXABILITY
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CPlayer.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessYesNoQuestion.h"
#include "engine/CInputProcessCameraLookAround.h"

void CPlayer::InitModeYesNoQuestion(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessYesNoQuestion->PreviousMode = mode;
    InputProcessYesNoQuestion->AddToInterface(*PlayerInterface);
    InputProcessRightStickLookAround->AddToInterface(*PlayerInterface);
    CTCSpecialAbilities* abilities;
    if (IS_THING_ALIVE(PlayerCharacter) && PlayerCharacter->GetTC(TCI_SPECIAL_ABILITIES, &abilities))
        abilities->CancelCurrentMutexAbility();
}
