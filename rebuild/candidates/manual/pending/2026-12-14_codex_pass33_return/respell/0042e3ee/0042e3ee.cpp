// Leaf: ?Input@CNewFrontendGameComponent@@AAEXXZ
// Flags: /Os /Oy-
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_RUN
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_CINPUTEVENT_GETCHAR
#define FABLE_RETAIL_CINPUTMANAGER_EVENTSCANEND
#define FABLE_RETAIL_CINPUTMANAGER_CLEAREVENTS
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_SETMOUSEMOVEMENT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_FRONTEND_JOYSTICK_PASS33
#define FABLE_RETAIL_FRONTEND_INPUT_PASS33
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CInputManager.h"
#include "engine/CConsole.h"
#include "engine/CGameJoystickManager.h"
#include "engine/NUISystem_enums.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CNewFrontendGameComponent.h"

extern CInputManager* GPInputManager;
extern const float DELTA_NOTIONAL_ZERO;

void CNewFrontendGameComponent::Input()
{
    if (m_inputDelayTimer.IsRunning()) {
        GPInputManager->ClearEvents();
        return;
    }
    CInputEventScanInfo scan;
    CInputEvent event;
    CInputEvent lastEvent;
    GPInputManager->Update();
    unsigned long flags = 0;
    for (bool more = GPInputManager->EventScanStart(scan, event); more; more = GPInputManager->EventScanNext(scan, event)) {
        switch (event.GetType()) {
        case 1:
            CTBaseSingleton<CConsole>::Get().ProcessInput(event);
            if (event.GetKey() == 0x6f) flags |= 4;
            if (event.GetKey() == 0x70) flags |= 8;
            if (event.GetKey() == 0x6d) flags |= 1;
            if (event.GetKey() == 0x72) flags |= 2;
            if (event.GetKey() == 0x1e) flags |= 0x100;
            if (event.GetKey() == 0x30) flags |= 0x200;
            if (event.GetKey() == 0x15) flags |= 0x20000;
            NUISystem::CManager::GetInstance()->SetKeyPressed(event.GetKey());
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_KEY_DOWN);
            break;
        case 4:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_CLICK);
            break;
        case 6:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT_MOUSE_RELEASE);
            break;
        case 7:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MIDDLE_MOUSE_CLICK);
            break;
        case 10:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT_MOUSE_CLICK);
            break;
        case 13: {
            C2DVector movement(event.Data.MouseMovement.X, event.Data.MouseMovement.Y);
            NUISystem::CManager::GetInstance()->SetMouseMovement(movement);
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
            break;
        }
        case 14:
            if (event.GetMouseWheelMovement() > DELTA_NOTIONAL_ZERO)
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_WHEEL_UP);
            else if (event.GetMouseWheelMovement() < -DELTA_NOTIONAL_ZERO)
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_WHEEL_DOWN);
            break;
        case 15:
            NUISystem::CManager::GetInstance()->SetKeyPressed(event.GetChar());
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_CHAR_DOWN);
            break;
        case 17:
            if (m_bAllowInputs) {
                C2DVector stick = event.GetJoystickPosition();
                if (stick.Y > 0.25f) flags |= 2;
                else if (stick.Y < -0.25f) flags |= 1;
                if (stick.X > 0.25f) flags |= 8;
                else if (stick.X < -0.25f) flags |= 4;
            }
            break;
        case 19: {
            bool activePad = true;
            if (CGameJoystickManager::Get().HasExplicitMainPlayerJoystickDeviceNumber())
                activePad = CGameJoystickManager::Get().GetMainPlayerJoystickDeviceNumber() == event.GetDeviceNumber();
            if (m_bAllowInputs && activePad) {
                LastActiveJoystickDeviceNumber = event.GetDeviceNumber();
                switch (event.GetJoystickButton()) {
                case 1:  flags |= 0x10000; break;
                case 2:  flags |= 0x20000; break;
                case 4:  flags |= 0x100; break;
                case 5:  flags |= 0x200; break;
                case 11: flags |= 0x400; break;
                case 12: flags |= 0x800; break;
                case 13: m_dwDPadTriggerState |= 0x10; break;
                case 14: m_dwDPadTriggerState |= 0x20; break;
                case 15: m_dwDPadTriggerState |= 0x40; break;
                case 16: m_dwDPadTriggerState |= 0x80; break;
                }
            }
            break;
        }
        case 21:
            if (m_bAllowInputs) {
                switch (event.GetJoystickButton()) {
                case 13: m_dwDPadTriggerState &= ~0x10; break;
                case 14: m_dwDPadTriggerState &= ~0x20; break;
                case 15: m_dwDPadTriggerState &= ~0x40; break;
                case 16: m_dwDPadTriggerState &= ~0x80; break;
                }
            }
            break;
        case 22:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_BUTTON_4_CLICK);
            break;
        case 23:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_BUTTON_5_CLICK);
            break;
        case 24:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_BUTTON_6_CLICK);
            break;
        case 25:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_BUTTON_7_CLICK);
            break;
        case 26:
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_MOUSE_BUTTON_8_CLICK);
            break;
        }
    }
    GPInputManager->EventScanEnd(scan);
    if (m_dwDPadTriggerState)
        flags |= m_dwDPadTriggerState;
    if (flags) {
        m_attractModeTimer.Reset();
        if (m_RepeatTimer.IsRunning()) {
            if (m_RepeatTimer.GetElapsedSeconds() < m_fRepeatDelay)
                return;
            m_fRepeatDelay = 0.085f;
            m_RepeatTimer.StartZero();
        } else {
            m_fRepeatDelay = 0.333f;
            m_RepeatTimer.StartZero();
        }
    } else {
        m_fRepeatDelay = 0.333f;
        m_RepeatTimer.Stop();
    }
    if (flags & 0x400)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SELECT);
    else if (flags & 0x800)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
    else if (flags & 0x100)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SELECT);
    else if (flags & 0x200)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
    else if (flags & 0x20000)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_DELETE);
    else if (flags & 4 || flags & 0x40) {
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_LEFT);
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SLIDER_LEFT);
    } else if (flags & 8 || flags & 0x80) {
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_RIGHT);
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SLIDER_RIGHT);
    } else if (flags & 1 || flags & 0x10)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_UP);
    else if (flags & 2 || flags & 0x20)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_DOWN);
    else if (flags & 0x1000)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_KEYBOARD_ARROWLEFT);
    else if (flags & 0x2000)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_KEYBOARD_ARROWRIGHT);
    else if (flags & 0x4000)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_KEYBOARD_SPACE);
    else if (flags & 0x8000)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_KEYBOARD_BACKSPACE);
    else if (flags & 0x10000)
        NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_X);
}
