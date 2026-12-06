// CPlayer::InitModeCutScene(EPlayerMode mode, CProcessedInput* input) -- entering cut-scene mode: unless abilities are kept through cut
//   scenes, cancel the live player character's mutex special ability; then put the click-past-text and cut-scene input processes on the
//   player interface
// Leaf: ?InitModeCutScene@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00634920, 143 bytes, thiscall `ret 8`: IS_THING_ALIVE(PlayerCharacter) inline (GetPItem 0x00A01B50, null test,
//   Dead bit +0x91), KeepAbilitiesDuringCutscenes (+0x224) tested, the expanded GetTC on a third GetPItem (bit 167, LowerBound 0x0040F020)
//   and CTCSpecialAbilities::CancelCurrentMutexAbility 0x0072B420; then AddToInterface(*PlayerInterface) on InputProcessClickPastText (+0x140)
//   and InputProcessCutScene (+0x1A4).
// Identity: Ego_r.pdb + FableWin.pdb ?InitModeCutScene@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table initialiser
//   0x0121AF20 binds it (reloc_bindings.tsv). Same ability tail as InitModeTavernGame 0x00636380 (this batch).
// Model: engine/CPlayer.h (PlayerCharacter, KeepAbilitiesDuringCutscenes, the input-process scoped_ptrs, PlayerInterface),
//   engine/CGamePlayerInterface.h, engine/ThingAlive.h IS_THING_ALIVE, engine/CThing.h GetTC (GETTC_EXPANDED), engine/CTCSpecialAbilities.h
//   with the new declaration-only opt-in FABLE_RETAIL_CTCSPECIALABILITIES_CANCELCURRENTMUTEXABILITY.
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
#include "engine/CInputProcessClickPastText.h"
#include "engine/CInputProcessCutScene.h"

void CPlayer::InitModeCutScene(EPlayerMode mode, CProcessedInput* input)
{
    CTCSpecialAbilities* abilities;
    if (IS_THING_ALIVE(PlayerCharacter) && !KeepAbilitiesDuringCutscenes && PlayerCharacter->GetTC(TCI_SPECIAL_ABILITIES, &abilities))
        abilities->CancelCurrentMutexAbility();
    InputProcessClickPastText->AddToInterface(*PlayerInterface);
    InputProcessCutScene->AddToInterface(*PlayerInterface);
}