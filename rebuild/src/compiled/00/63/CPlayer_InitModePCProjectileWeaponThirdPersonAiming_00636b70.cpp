// CPlayer::InitModePCProjectileWeaponThirdPersonAiming(EPlayerMode mode, CProcessedInput* input) -- entering the PC third-person ranged-weapon aiming
// mode: attach fifteen creature-control input processes, set the aiming flag, drop a carried thing in mode 0x22, make sure the creature's mode 0x19
// is on (re-adding mode 0x0C when that is current) and switch the player to aggressive mode
// Leaf: ?InitModePCProjectileWeaponThirdPersonAiming@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00636B70, 456 bytes, __fastcall, `ret 8`. Name: Ego_r.pdb / FableWin.pdb (private).
// Form: the header-based CPlayer InitMode rows (landed InitModeBerserk 0x006338D0: FABLE_RETAIL_PLAYER_INPUTPROCESSES scoped_ptr members, the
//   CAInputProcess::AddToInterface virtual slot 1 with *PlayerInterface +0x0C) plus the landed InitModeUseProjectileWeaponThirdPerson 0x00635E90's
//   mode-manager tail. Members (engine/CPlayer.h): the 15 input processes at +0x104 / +0x188 / +0x16C / +0x170 / +0x1F4 / +0x158 / +0x15C / +0x160 /
//   +0x164 / +0x184 / +0x168 / +0x17C / +0x1A0 / +0x1E8 / +0x1C0 in retail call order, PCProjectileWeaponThirdPersonAimingMode +0x21A.
// Callees: ?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ 0x00487DC0; CThing::GetTC expanded (TCI_ENTITY_MODE_MANAGER 49,
//   TCI_CARRYING 70; out pointers zero-initialised, as retail's xor ebx / xor ebp); ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ
//   0x0073A6E0 then CModeBase::GetType (virtual slot 1); ?IsPrimarySlotFree@CTCCarrying@@QBE_NXZ 0x006A1270,
//   ?RemoveThingFromPrimarySlot@CTCCarrying@@QAEPAVCThing@@_N@Z 0x006A1E00; ?AddMode@CTCCreatureModeManager@@QAE_NK@Z 0x0073AE10,
//   ?RemoveMode@CTCCreatureModeManager@@QAEXK@Z 0x0073ABA0; ?SetAggressiveMode@CPlayer@@QAEX_N@Z 0x00487EB0.
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPLAYER_AGGRESSIVEMODE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCCarrying.h"
#include "engine/CPlayer.h"
class CEnginePrimitivePrepareInfo;                     // CInputProcessManager::PreparePrimitivesForEngine's parameter
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessControlCreature.h"
#include "engine/CInputProcessControlCreatureActivateZTarget.h"
#include "engine/CInputProcessControlCreatureRightStick.h"
#include "engine/CInputProcessCameraLookAround.h"
#include "engine/CInputProcessCycleSpecialCameraModes.h"
#include "engine/CInputProcessCreatureMovement.h"
#include "engine/CInputProcessBlock.h"
#include "engine/CInputProcessDebugControls.h"
#include "engine/CInputProcessQuickAccessItems.h"
#include "engine/CInputProcessCombat.h"
#include "engine/CInputProcessUseRangedWeapon.h"
#include "engine/CInputProcessSpecialAbilities.h"
#include "engine/CInputProcessJumpingAndRolling.h"
#include "engine/CInputProcessSetRangedWeaponMode.h"
#include "engine/CInputProcessStrafe.h"
#include "engine/CInputProcessCreatureMovementWatchForControlAngleChange.h"
#include "engine/CInputProcessWatchForRangedWeaponThirdPersonModeTermination.h"

void CPlayer::InitModePCProjectileWeaponThirdPersonAiming(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessControlCreature->AddToInterface(*PlayerInterface);
    InputProcessControlCreatureActivateZTarget->AddToInterface(*PlayerInterface);
    InputProcessControlCreatureRightStick->AddToInterface(*PlayerInterface);
    InputProcessRightStickLookAround->AddToInterface(*PlayerInterface);
    InputProcessStrafe->AddToInterface(*PlayerInterface);
    InputProcessBlock->AddToInterface(*PlayerInterface);
    InputProcessDebugControls->AddToInterface(*PlayerInterface);
    InputProcessQuickAccessItems->AddToInterface(*PlayerInterface);
    InputProcessCombat->AddToInterface(*PlayerInterface);
    InputProcessUseRangedWeapon->AddToInterface(*PlayerInterface);
    InputProcessSpecialAbilities->AddToInterface(*PlayerInterface);
    InputProcessJumpingAndRolling->AddToInterface(*PlayerInterface);
    InputProcessSetRangedWeaponMode->AddToInterface(*PlayerInterface);
    InputProcessWatchForControlAngleChange->AddToInterface(*PlayerInterface);
    InputProcessWatchForRangedWeaponThirdPersonModeTermination->AddToInterface(*PlayerInterface);
    PCProjectileWeaponThirdPersonAimingMode = true;
    CThingPlayerCreature* creature = GetPControlledCreature();
    CTCCreatureModeManager* modes = 0;
    creature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    if (modes->GetCurrentMode().GetType() == 0x22) {
        CTCCarrying* carrying = 0;
        creature->GetTC(TCI_CARRYING, &carrying);
        if (!carrying->IsPrimarySlotFree())
            carrying->RemoveThingFromPrimarySlot(false);
    }
    unsigned long current = modes->GetCurrentMode().GetType();
    if (current != 0x19)
        modes->AddMode(0x19);
    if (current == 0x0C) {
        modes->RemoveMode(current);
        modes->AddMode(current);
    }
    SetAggressiveMode(true);
}