// CPlayer::InitModeOracleMinigame(EPlayerMode mode, CProcessedInput* input) -- entering the minigame mode: put its input processes on the player interface,
//   then, if the player character is alive and has special abilities, cancel the ability holding the mutex
// Leaf: ?InitModeOracleMinigame@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006367C0, 131 bytes, thiscall `ret 8`: AddToInterface(*PlayerInterface) (CAInputProcess slot 1, PlayerInterface
//   +0x0C) on InputProcessOracleMinigame (+0x1EC) then InputProcessQuickAccessItems (+0x160); IS_THING_ALIVE(PlayerCharacter) inline (GetPItem 0x00A01B50, the null test, the Dead bit +0x91), then the expanded GetTC
//   on a third GetPItem (bit 167 tested as the byte +0x34's sign, LowerBound 0x0040F020, the end-or-greater choice) and
//   CTCSpecialAbilities::CancelCurrentMutexAbility 0x0072B420 on the component.
// Identity: Ego_r.pdb + FableWin.pdb ?InitModeOracleMinigame@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table initialiser 0x0121AF20
//   binds it (reloc_bindings.tsv); PLAYER_MODE_ORACLE_MINIGAME is the mode, UninitModeOracleMinigame 0x00633BB0 its Uninit partner. Callees bound: ?GetPItem@CBaseIntelligentPointer@@..., LowerBound,
//   ?CancelCurrentMutexAbility@CTCSpecialAbilities@@QAEXXZ.
// Model: engine/CPlayer.h (PlayerCharacter, the input-process scoped_ptrs, PlayerInterface), engine/CGamePlayerInterface.h (: CInputProcessManager,
//   as the landed UninitModeQuestCompletionUI 0x00633B40), engine/ThingAlive.h IS_THING_ALIVE, engine/CThing.h GetTC (GETTC_EXPANDED),
//   engine/CTCSpecialAbilities.h with the new declaration-only opt-in FABLE_RETAIL_CTCSPECIALABILITIES_CANCELCURRENTMUTEXABILITY.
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
#include "engine/CInputProcessOracleMinigame.h"
#include "engine/CInputProcessQuickAccessItems.h"

void CPlayer::InitModeOracleMinigame(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessOracleMinigame->AddToInterface(*PlayerInterface);
    InputProcessQuickAccessItems->AddToInterface(*PlayerInterface);
    CTCSpecialAbilities* abilities;
    if (IS_THING_ALIVE(PlayerCharacter) && PlayerCharacter->GetTC(TCI_SPECIAL_ABILITIES, &abilities))
        abilities->CancelCurrentMutexAbility();
}