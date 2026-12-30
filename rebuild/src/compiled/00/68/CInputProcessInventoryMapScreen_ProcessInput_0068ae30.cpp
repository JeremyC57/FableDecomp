// CInputProcessInventoryMapScreen::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- route input to the front end and the hero's inventory map (component 0x1B): pressed / held / released menu actions become front-end events, held action 0x48 queues a close-inventory game event, released d-pad actions zoom (front-end slot 38) or pan the map, mouse moves update the cursor and the wheel scrolls the menu
// NF64 (round 7, q10652): the local IsEventButtonPressed / Held / Released redeclarations on the derived class are gone; the calls bind
//   the Ego_r.pdb + FableWin.pdb protected const CInputProcessGameBase members (overlay opt-in FABLE_RETAIL_CINPUTPROCESSGAMEBASE_ISEVENTBUTTON).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0068AE30, length 1106 bytes, `ret 8`.
// Callees: CPlayer::GetPControlledCreature @ 0x00487DC0, CVectorMap LowerBound @ 0x0040F020, CInputProcessGameBase::
//   IsEventButtonPressed @ 0x00687A90 / IsEventButtonReleased @ 0x00687BD0 / IsEventButtonHeld @ 0x00687B30 /
//   IsEventGameAction @ 0x00687CF0, NUISystem::CManager::GetInstance @ 0x0041E5F2 (+ slot 0 SendEvent, slot 38
//   +0x98, ScrollMenu @ 0x0041DA2D), CPlayerManager::GetMainPlayerNumber @ 0x00449700, CMainGameComponent::AddGameEvent
//   @ 0x0041649C (on 0x013B86A0), CTCInventoryMap::PanMap @ 0x005FB140, CInputEvent::GetMouseWheelMovement @ 0x00A03BB0,
//   floor @ 0x00689370, CProcessedInput::SetAsPerformedEvent @ 0x00A0D390, __security_check_cookie @ 0x00BFE9F9.
// GS note: /GS -- the CGameEvent's 32-byte data array gives the cookie frame.
// Layout: engine/CInputProcessGameBase.h (MyPlayer +0x18); the game event, mouse position and component-map
//   lookups as the landed siblings CInputProcessQuestCompletionUI::ProcessInput 0x00691130 and
//   CTCInventoryBase::AddCloseInventoryEvent 0x005BC527.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0068ae30 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ProcessInput@CInputProcessInventoryMapScreen@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Flags: /GS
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
#include "engine/CInputProcessInventoryMapScreen.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameEvent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryMap.h"

float __cdecl floor(float value);

void CInputProcessInventoryMapScreen::ProcessInput(const CInputEvent& event, CProcessedInput& processed)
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
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_LEFT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_RIGHT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SELECT);
        else
            return;
    } else if (IsEventButtonReleased(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_RELEASE);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_MOUSE_RELEASE);
        else if (IsEventGameAction(GAME_ACTION_TOGGLE_LIVE_GUI, event)) {
            CGameEvent closeEvent(0x1b);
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
