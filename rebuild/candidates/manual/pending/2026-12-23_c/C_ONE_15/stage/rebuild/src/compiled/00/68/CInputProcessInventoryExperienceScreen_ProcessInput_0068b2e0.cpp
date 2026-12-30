// CInputProcessInventoryExperienceScreen::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- turns the menu actions into events of the user interface, closes the inventory, zooms and moves the map
// Leaf: ?ProcessInput@CInputProcessInventoryExperienceScreen@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0068B2E0, `ret 8`; class table 0x012377D4 slot 4.
// Callees: CPlayer::GetPControlledCreature 0x00487DC0, the LowerBound of the interface map 0x0040F020 (GetTC is expanded), the event queries of
//   CInputProcessGameBase 0x00687A90 0x00687BD0 0x00687B30 0x00687CF0, NUISystem::CManager::GetInstance 0x0041E5F2 and ScrollMenu 0x0041DA2D,
//   CPlayerManager::GetMainPlayerNumber 0x00449700, CMainGameComponent::AddGameEvent 0x0041649C, CTCInventoryMap::PanMap 0x005FB140,
//   CInputEvent::GetMouseWheelMovement 0x00A03BB0, floor(float) 0x00689370, CProcessedInput::SetAsPerformedEvent 0x00A0D390.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_SETMOUSEMOVEMENT
#define FABLE_RETAIL_CMANAGER_SCROLLMENU
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_INPUT_PAN_MAP_PASS33
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_EGAMEEVENTTYPE_CLOSE_HERO_INFO_SCREEN
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCINVENTORYMAP_STATGETINTERFACETYPE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/NUISystem_enums.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CInputProcessInventoryExperienceScreen.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameEvent.h"
#include "engine/EGameEventType.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryMap.h"

void CInputProcessInventoryExperienceScreen::ProcessInput(const CInputEvent& event, CProcessedInput& processed)
{
    CTCInventoryMap* map = 0;
    MyPlayer->GetPControlledCreature()->GetTC(&map);
    if (IsEventButtonPressed(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_CLICK);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
        else if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_UP, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_UP);
        else if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_DOWN, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_DOWN);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UP, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_UP);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_DOWN, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_DOWN);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_LEFT, event)) {
            if (!NUISystem::CManager::GetInstance()->IsExclusivelyObserved())
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
        } else if (IsEventGameAction(GAME_ACTION_INVENTORY_RIGHT, event)) {
            if (!NUISystem::CManager::GetInstance()->IsExclusivelyObserved())
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SELECT);
        } else
            return;
    } else if (IsEventButtonReleased(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_RELEASE);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_MOUSE_RELEASE);
        else if (IsEventGameAction(GAME_ACTION_TOGGLE_LIVE_GUI, event)) {
            if (NUISystem::CManager::GetInstance()->IsExclusivelyObserved())
                return;
            CGameEvent closeEvent(GAME_EVENT_CLOSE_HERO_INFO_SCREEN);
            closeEvent.SetPlayer(CMainGameComponent::Get()->GetPlayerManager().GetMainPlayerNumber());
            CMainGameComponent::Get()->AddGameEvent(closeEvent);
        } else
            return;
    } else if (IsEventButtonHeld(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_HELD);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_MOUSE_HELD);
        else if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_UP, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_UP);
        else if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_DOWN, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_DOWN);
        else if (IsEventGameAction(GAME_ACTION_ZOOM_MAP_IN, event)) {
            C2DVector zoom(1.0f, 1.0f);
            NUISystem::CManager::GetInstance()->SetRightStickForce(zoom);
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_ZOOM_IN);
        } else if (IsEventGameAction(GAME_ACTION_ZOOM_MAP_OUT, event)) {
            C2DVector zoom(-1.0f, -1.0f);
            NUISystem::CManager::GetInstance()->SetRightStickForce(zoom);
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_ZOOM_OUT);
        } else if (IsEventGameAction(GAME_ACTION_SCROLL_MAP_UP, event)) {
            if (map)
                map->PanMap(C2DVector(0.0f, -1.0f));
        } else if (IsEventGameAction(GAME_ACTION_SCROLL_MAP_DOWN, event)) {
            if (map)
                map->PanMap(C2DVector(0.0f, 1.0f));
        } else if (IsEventGameAction(GAME_ACTION_SCROLL_MAP_LEFT, event)) {
            if (map)
                map->PanMap(C2DVector(-1.0f, 0.0f));
        } else if (IsEventGameAction(GAME_ACTION_SCROLL_MAP_RIGHT, event)) {
            if (map)
                map->PanMap(C2DVector(1.0f, 0.0f));
        } else
            return;
    } else if (IsEventGameAction(GAME_ACTION_MOVE_MOUSE_ON_GUI, event)) {
        C2DVector position(*(const float*)&event.Data.Raw[0x0C], *(const float*)&event.Data.Raw[0x10]);   // the event's mouse movement (FableWin.pdb: read here from the event's data)
        NUISystem::CManager::GetInstance()->SetMouseMovement(position);
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
    } else if (IsEventGameAction(GAME_ACTION_SCROLL_MENU, event))
        NUISystem::CManager::GetInstance()->ScrollMenu((long)floor(event.GetMouseWheelMovement() * 0.008333334f));
    else
        return;
    processed.SetAsPerformedEvent();
}
