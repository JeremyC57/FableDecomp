// CPlayer::~CPlayer() -- the destructor: clears the pointers to the managers; the members then release the definition, the mode list, the 66 input processes,
// the hero's log book and the two creatures
// Leaf: ??1CPlayer@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00488020, 1200 bytes. Its one call stands at 0x0044BE33, in the deleting destructor 0x0044BE30. Class table: 0x01231CC4 (RTTI .?AVCPlayer@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb; Ego_r.pdb and FableWin.pdb list the destructor in player.obj.
// Callees: ~list<EPlayerMode> 0x0044B970, ~CBaseIntelligentPointer 0x00A01C10, operator delete 0x00BFE9BC, ~CInitBaseClass 0x0099A410.
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYER_LIFETIME
#define FABLE_RETAIL_PLAYER_CREATECHARACTER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_PLAYER_MODES_LIST
#define FABLE_RETAIL_CCAMERA
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR             // the default constructor of CCamera
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_CINPUTPROCESSJUMPINGANDROLLING_IMPLICIT_DTOR   // the deleting destructor 0x0048D390 has the destructor expanded
#define FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_DEQUE_MEMBER   // the deleting destructor 0x0048D680 destroys the deque at +0x28
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY           // ~_List_base: 0x0048CA00, 0x0048CA60
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY               // ~deque<C2DVector>: 0x0048D520
#include "stlport/fable_containers.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessBButtonExitMode.h"
#include "engine/CInputProcessBetting.h"
#include "engine/CInputProcessBlock.h"
#include "engine/CInputProcessBoastUI.h"
#include "engine/CInputProcessCameraLookAround.h"
#include "engine/CInputProcessClickPastText.h"
#include "engine/CInputProcessCombat.h"
#include "engine/CInputProcessConsole.h"
#include "engine/CInputProcessControlCreature.h"
#include "engine/CInputProcessControlCreatureActivateZTarget.h"
#include "engine/CInputProcessControlCreatureActivateZTargetOnPress.h"
#include "engine/CInputProcessControlCreatureRightStick.h"
#include "engine/CInputProcessControlFreeCamera.h"
#include "engine/CInputProcessControlSpirit.h"
#include "engine/CInputProcessCreatureMovement.h"
#include "engine/CInputProcessCreatureMovementWatchForControlAngleChange.h"
#include "engine/CInputProcessCreditsUI.h"
#include "engine/CInputProcessCutScene.h"
#include "engine/CInputProcessCycleSpecialCameraModes.h"
#include "engine/CInputProcessDead.h"
#include "engine/CInputProcessDebugControls.h"
#include "engine/CInputProcessDigging.h"
#include "engine/CInputProcessFireheartMinigame.h"
#include "engine/CInputProcessFirstPerson.h"
#include "engine/CInputProcessFirstPersonLookAround.h"
#include "engine/CInputProcessFirstPersonTargeting.h"
#include "engine/CInputProcessFishing.h"
#include "engine/CInputProcessFreezeControls.h"
#include "engine/CInputProcessHeroAbilitiesScreen.h"
#include "engine/CInputProcessHeroInformationScreens.h"
#include "engine/CInputProcessInGameMenu.h"
#include "engine/CInputProcessInventory.h"
#include "engine/CInputProcessInventoryClothing.h"
#include "engine/CInputProcessInventoryExperienceScreen.h"
#include "engine/CInputProcessInventoryMagicScreen.h"
#include "engine/CInputProcessInventoryMapScreen.h"
#include "engine/CInputProcessInventoryQuestsScreen.h"
#include "engine/CInputProcessInventoryStatsScreen.h"
#include "engine/CInputProcessInventoryTradeScreen.h"
#include "engine/CInputProcessInventoryWeapons.h"
#include "engine/CInputProcessJumpingAndRolling.h"
#include "engine/CInputProcessLightning.h"
#include "engine/CInputProcessMain.h"
#include "engine/CInputProcessOracleMinigame.h"
#include "engine/CInputProcessParalysed.h"
#include "engine/CInputProcessPhotojournalCapture.h"
#include "engine/CInputProcessProjectileTargetingAnalogueZoom.h"
#include "engine/CInputProcessQuestCompletionUI.h"
#include "engine/CInputProcessQuickAccessItems.h"
#include "engine/CInputProcessQuickAccessMenu.h"
#include "engine/CInputProcessRebootGame.h"
#include "engine/CInputProcessSetRangedWeaponMode.h"
#include "engine/CInputProcessSetRangedWeaponThirdPersonMode.h"
#include "engine/CInputProcessSpecialAbilities.h"
#include "engine/CInputProcessStrafe.h"
#include "engine/CInputProcessTargetLockCycleTargets.h"
#include "engine/CInputProcessTargetLockRightStickTargetSelect.h"
#include "engine/CInputProcessTavernGame.h"
#include "engine/CInputProcessToggleViewHeroMode.h"
#include "engine/CInputProcessUseEnvironment.h"
#include "engine/CInputProcessUseRangedWeapon.h"
#include "engine/CInputProcessUseRangedWeaponZLock.h"
#include "engine/CInputProcessWatchForRangedWeaponThirdPersonModeTermination.h"
#include "engine/CInputProcessWatchForWillChargeUpThirdPersonModeTermination.h"
#include "engine/CInputProcessYesNoQuestion.h"
#include "engine/CInputProcessZTarget.h"

CPlayer::~CPlayer()
{
    PlayerInterface = 0;
    PlayerManager = 0;
    Component = 0;
    World = 0;
    DefinitionManager = 0;
}
