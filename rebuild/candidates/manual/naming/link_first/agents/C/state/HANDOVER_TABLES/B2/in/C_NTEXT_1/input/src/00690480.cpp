// CInputProcessInGameMenu::ProcessInput(const CInputEvent& event, CProcessedInput& processed_input) -- sticks and keys while the in-game menu is open: up, down, left, right, choose, back, close, and from the menu to the inventory
// Flags: /GS
// Leaf: ?ProcessInput@CInputProcessInGameMenu@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00690480, 836 bytes.
// Slot 4 of the class table 0x01237CC0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_CINPUTEVENT_ALL_EVENTTYPES
#define FABLE_RETAIL_CONTROL_CREATURE_INPUT_PASS27
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_CGAMEEVENT_INLINE_ADDMORE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_LIFETIME
#define FABLE_RETAIL_CTCINGAMEMENU_RECEIVINGINPUT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/EGameAction.h"
#include "engine/EGameEventType.h"
#include "engine/CInputEvent.h"
#include "engine/CInputProcessGameBase.h"
#include "engine/CInputProcessInGameMenu.h"
#include "engine/CProcessedInput.h"
#include "engine/CGameEvent.h"
#include "engine/NUISystem_enums.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ThingAlive.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInGameMenu.h"

void CInputProcessInGameMenu::ProcessInput(const CInputEvent& event, CProcessedInput& processed_input)
{
    if (PInGameMenu->SaveGameIndex != -1)
        return;
    if (event.GetType() == IE_JOYSTICK_POSITION) {
        C2DVector stick = event.GetJoystickPosition();
        if (stick.Y > 0.6f) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_DOWN);
            processed_input.SetAsPerformedEvent();
        } else if (stick.Y < -0.6f) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_UP);
            processed_input.SetAsPerformedEvent();
        }
        if (stick.X > 0.6f) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SLIDER_RIGHT);
            processed_input.SetAsPerformedEvent();
        } else if (stick.X < -0.6f) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SLIDER_LEFT);
            processed_input.SetAsPerformedEvent();
        }
    } else if (event.GetType() == IE_JOYSTICK_POSITION2) {
        C2DVector stick = event.GetJoystickPosition();
        if (stick.Y > 0.6f) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_DOWN);
            processed_input.SetAsPerformedEvent();
        } else if (stick.Y < -0.6f) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_UP);
            processed_input.SetAsPerformedEvent();
        }
    } else if (IsEventButtonPressed(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_UP, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_UP);
            processed_input.SetAsPerformedEvent();
        } else if (IsEventGameAction(GAME_ACTION_INVENTORY_DOWN, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_DOWN);
            processed_input.SetAsPerformedEvent();
        } else if (IsEventGameAction(GAME_ACTION_INVENTORY_LEFT, event)) {
            if (PInGameMenu->IsAnySliderReceivingInput())
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SLIDER_LEFT);
            else if (!PInGameMenu->IsQuitMenuReceivingInput() && !PInGameMenu->IsSaveMenuReceivingInput() && !PInGameMenu->IsLoadMenuReceivingInput())
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
            processed_input.SetAsPerformedEvent();
        } else if (IsEventGameAction(GAME_ACTION_INVENTORY_RIGHT, event)) {
            if (PInGameMenu->IsAnySliderReceivingInput())
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SLIDER_RIGHT);
            else if (!PInGameMenu->IsQuitMenuReceivingInput() && !PInGameMenu->IsSaveMenuReceivingInput() && !PInGameMenu->IsLoadMenuReceivingInput())
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SELECT);
            processed_input.SetAsPerformedEvent();
        } else if (IsEventGameAction(GAME_ACTION_INVENTORY_A, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SELECT);
            processed_input.SetAsPerformedEvent();
        } else if (IsEventGameAction(GAME_ACTION_INVENTORY_B, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
            processed_input.SetAsPerformedEvent();
        } else if (IsEventGameAction(GAME_ACTION_OPEN_IN_GAME_MENU, event)) {
            PInGameMenu->CloseInGameMenuViaGameEvent();
            processed_input.SetAsPerformedEvent();
        } else if (IsEventGameAction(GAME_ACTION_OPEN_INVENTORY, event)) {
            PInGameMenu->CloseInGameMenuViaGameEvent();
            CThingPlayerCreature* const& hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
            if (IS_THING_ALIVE(hero)) {
                CGameEvent game_event(GAME_EVENT_OPEN_HERO_INFO_SCREEN);
                game_event.SetPlayer(hero->GetPlayerNumber());
                game_event.AddSLONG(4);
                CMainGameComponent::Get()->AddGameEvent(game_event);
            }
            processed_input.SetAsPerformedEvent();
        }
    } else if (IsEventButtonHeld(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_UP, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_UP);
            processed_input.SetAsPerformedEvent();
        } else if (IsEventGameAction(GAME_ACTION_INVENTORY_DOWN, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_DOWN);
            processed_input.SetAsPerformedEvent();
        }
    }
}
