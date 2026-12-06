// CPlayer::UninitModeUseProjectileWeaponThirdPerson(EPlayerMode mode, CProcessedInput* input) -- leaving the third-person projectile-weapon
//   mode: take the twelve third-person control input processes off the interface, then drop creature mode 25 from the live controlled
//   creature's mode manager
// Leaf: ?UninitModeUseProjectileWeaponThirdPerson@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00635FC0, 219 bytes, thiscall `ret 8`: RemoveFromInterface 0x00A0D2D0 on ControlCreature (+0x104), ControlCreatureActivateZTarget (+0x188), UseRangedWeapon (+0x184), RightStickLookAround (+0x170), JumpingAndRolling (+0x17C), Block (+0x158), ControlCreatureRightStick (+0x16C), CreatureMovement (+0x150), SetRangedWeaponMode (+0x1A0), WatchForRangedWeaponThirdPersonModeTermination (+0x1C0), SpecialAbilities (+0x168), WatchForControlAngleChange (+0x1E8)
//   (in that order); GetPControlledCreature 0x00487DC0, the null and dead (+0x91 bit 0) tests, the null-initialised GetTC for
//   TCI_ENTITY_MODE_MANAGER (0x31) then CTCCreatureModeManager::RemoveMode(25) 0x0073ABA0 (the same tail as the twin
//   UninitModeChargeUpWillSpell 0x006361A0, without its player-mode removal).
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeUseProjectileWeaponThirdPerson@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer
//   mode-table initialiser 0x0121AF20 binds it (reloc_bindings.tsv).
// Model: engine/CPlayer.h (FABLE_RETAIL_PLAYER + _INPUTPROCESSES), engine/CThing.h GetTC, engine/CTCCreatureModeManager.h (RemoveMode),
//   engine/CAInputProcess.h RemoveFromInterface.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessControlCreature.h"
#include "engine/CInputProcessControlCreatureActivateZTarget.h"
#include "engine/CInputProcessUseRangedWeapon.h"
#include "engine/CInputProcessCameraLookAround.h"
#include "engine/CInputProcessJumpingAndRolling.h"
#include "engine/CInputProcessBlock.h"
#include "engine/CInputProcessControlCreatureRightStick.h"
#include "engine/CInputProcessCreatureMovement.h"
#include "engine/CInputProcessSetRangedWeaponMode.h"
#include "engine/CInputProcessWatchForRangedWeaponThirdPersonModeTermination.h"
#include "engine/CInputProcessSpecialAbilities.h"
#include "engine/CInputProcessCreatureMovementWatchForControlAngleChange.h"

void CPlayer::UninitModeUseProjectileWeaponThirdPerson(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessControlCreature->RemoveFromInterface();
    InputProcessControlCreatureActivateZTarget->RemoveFromInterface();
    InputProcessUseRangedWeapon->RemoveFromInterface();
    InputProcessRightStickLookAround->RemoveFromInterface();
    InputProcessJumpingAndRolling->RemoveFromInterface();
    InputProcessBlock->RemoveFromInterface();
    InputProcessControlCreatureRightStick->RemoveFromInterface();
    InputProcessCreatureMovement->RemoveFromInterface();
    InputProcessSetRangedWeaponMode->RemoveFromInterface();
    InputProcessWatchForRangedWeaponThirdPersonModeTermination->RemoveFromInterface();
    InputProcessSpecialAbilities->RemoveFromInterface();
    InputProcessWatchForControlAngleChange->RemoveFromInterface();
    CThingPlayerCreature* hero = GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCCreatureModeManager* modes = 0;
        hero->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RemoveMode(25);
    }
}