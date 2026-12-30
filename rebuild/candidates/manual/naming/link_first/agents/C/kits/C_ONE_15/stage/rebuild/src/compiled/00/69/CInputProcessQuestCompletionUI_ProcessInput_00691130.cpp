// CInputProcessQuestCompletionUI::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- while the quest screen of the hero is open, its actions become events of the user interface or close it
// Leaf: ?ProcessInput@CInputProcessQuestCompletionUI@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00691130, 755 bytes, `ret 8`; class table 0x01237E00 slot 4.
// Callees: CPlayer::GetPControlledCreature 0x00487DC0, the LowerBound of the interface map 0x0040F020 (GetTC is expanded), the event queries of
//   CInputProcessGameBase 0x00687A90 0x00687BD0 0x00687B30 0x00687CF0, NUISystem::CManager::GetInstance 0x0041E5F2 and ScrollMenu 0x0041DA2D,
//   CTCQuestCompletionUI::Deactivate 0x005E3DF0, CInputEvent::GetMouseWheelMovement 0x00A03BB0, floor(float) 0x00689370,
//   CProcessedInput::SetAsPerformedEvent 0x00A0D390.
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
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GLOBALUPDATE
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DEACTIVATE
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
#include "engine/CInputProcessQuestCompletionUI.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameEvent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCQuestCompletionUI.h"

void CInputProcessQuestCompletionUI::ProcessInput(const CInputEvent& event, CProcessedInput& processed)
{
    CTCQuestCompletionUI* ui;
    if (!MyPlayer->GetPControlledCreature()->GetTC(&ui))
        return;
    if (!ui->IsActive() || ui->IsQuitting())
        return;
    if (IsEventButtonPressed(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_CLICK);
            processed.SetAsPerformedEvent();
            return;
        }
        if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
            processed.SetAsPerformedEvent();
            return;
        }
        if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_UP, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_UP);
            processed.SetAsPerformedEvent();
            return;
        }
        if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_DOWN, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_DOWN);
            processed.SetAsPerformedEvent();
            return;
        }
        if (IsEventGameAction(GAME_ACTION_TOGGLE_LIVE_GUI, event)) {
            if (ui->GetCompletion() == CTCQuestCompletionUI::QUEST_START || ui->GetCompletion() == CTCQuestCompletionUI::QUEST_SUCCESS)
                ui->Deactivate();
            processed.SetAsPerformedEvent();
        }
        return;
    }
    if (IsEventButtonReleased(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_RELEASE);
            processed.SetAsPerformedEvent();
            return;
        }
        if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_MOUSE_RELEASE);
            processed.SetAsPerformedEvent();
        }
        return;
    }
    if (IsEventButtonHeld(event)) {
        if (IsEventGameAction(GAME_ACTION_INVENTORY_SELECT, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_HELD);
            processed.SetAsPerformedEvent();
            return;
        }
        if (IsEventGameAction(GAME_ACTION_INVENTORY_UNSELECT, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_MOUSE_HELD);
            processed.SetAsPerformedEvent();
            return;
        }
        if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_UP, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_UP);
            processed.SetAsPerformedEvent();
            return;
        }
        if (IsEventGameAction(GAME_ACTION_SCROLL_DESCRIPTION_DOWN, event)) {
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_STICK_DOWN);
            processed.SetAsPerformedEvent();
        }
        return;
    }
    if (IsEventGameAction(GAME_ACTION_MOVE_MOUSE_ON_GUI, event)) {
        C2DVector position(*(const float*)&event.Data.Raw[0x0C], *(const float*)&event.Data.Raw[0x10]);   // the event's mouse movement (FableWin.pdb: read here from the event's data)
        NUISystem::CManager::GetInstance()->SetMouseMovement(position);
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
        processed.SetAsPerformedEvent();
        return;
    }
    if (IsEventGameAction(GAME_ACTION_SCROLL_MENU, event)) {
        NUISystem::CManager::GetInstance()->ScrollMenu((long)floor(event.GetMouseWheelMovement() * 0.008333334f));
        processed.SetAsPerformedEvent();
    }
}
