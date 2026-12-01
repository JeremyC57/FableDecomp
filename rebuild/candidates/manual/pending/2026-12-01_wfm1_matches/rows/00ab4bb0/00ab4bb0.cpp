// Leaf: ?GetNonExclusiveModeDeviceMouseEvent@CMouseDX@@IAE_NPAVCMouseEvent@@@Z
// Flags:
#define FABLE_RETAIL_NONEXCLUSIVE_MOUSE_EVENT_PASS30
#define FABLE_RETAIL_CMOUSE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_MOUSE
#define FABLE_RETAIL_WIN32_MOUSE
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_FRONTEND
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/C2DExtentsI.h"
#include "engine/CMouseDX.h"
#include "engine/CSystemManager.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"

#include "engine/CMouseEvent.h"

bool CMouseDX::GetNonExclusiveModeDeviceMouseEvent(CMouseEvent* event)
{
    C2DBoxF box;
    if (GFGetSystemManager()->GetDisplayManager()) {
        POINT mouse_pos;
        float mouse_x, mouse_y;
        POINT window_pos;
        RECT window_rect;
        HWND win_handle = GFGetSystemManager()->GetApplicationWinHandle();
        GetCursorPos(&mouse_pos);
        window_pos.x = 0;
        window_pos.y = 0;
        ClientToScreen(win_handle, &window_pos);
        GetClientRect(win_handle, &window_rect);
        if (mouse_pos.x >= window_pos.x && mouse_pos.x < window_rect.right + window_pos.x
            && mouse_pos.y >= window_pos.y && mouse_pos.y < window_rect.bottom + window_pos.y) {
            mouse_pos.x -= window_pos.x;
            mouse_pos.y -= window_pos.y;
            mouse_x = mouse_pos.x;
            mouse_y = mouse_pos.y;
            C2DExtentsI screen_dims = GFGetSystemManager()->GetDisplayManager()->GetBackBuffer().GetDimensions();
            if (mouse_x >= 0 && mouse_x < screen_dims.X && mouse_y >= 0 && mouse_y < screen_dims.Y) {
                if (mouse_x != NonExclusiveOldMouseX) {
                    event->Type = MOUSE_EVENT_MOVEMENTX;
                    event->Movement = mouse_x - NonExclusiveOldMouseX;
                    event->Time = GetTickCount() / 1000.0f;
                    NonExclusiveOldMouseX = mouse_x;
                    return true;
                }
                if (mouse_y != NonExclusiveOldMouseY) {
                    event->Type = MOUSE_EVENT_MOVEMENTY;
                    event->Movement = mouse_y - NonExclusiveOldMouseY;
                    event->Time = GetTickCount() / 1000.0f;
                    NonExclusiveOldMouseY = mouse_y;
                    return true;
                }
                if (mouse_y != Pos.Y || mouse_x != Pos.X) {
                    event->Type = MOUSE_EVENT_SET_POS;
                    event->PosX = mouse_x;
                    event->PosY = mouse_y;
                    event->Time = GetTickCount() / 1000.0f;
                    return true;
                }
            }
            if (GFGetSystemManager()->GetMouseZMove()) {
                event->Type = MOUSE_EVENT_WHEEL;
                event->Time = GetTickCount() / 1000.0f;
                event->Movement = (float)GFGetSystemManager()->GetMouseZMove();
                GFGetSystemManager()->ClearMouseZMove();
                return true;
            }
            bool button_0_pressed = GFGetSystemManager()->IsMouseButton0Pressed();
            bool button_1_pressed = GFGetSystemManager()->IsMouseButton1Pressed();
            bool button_2_pressed = GFGetSystemManager()->IsMouseButton2Pressed();
            bool button_3_pressed = GFGetSystemManager()->IsMouseButton3Pressed();
            bool button_4_pressed = GFGetSystemManager()->IsMouseButton4Pressed();
            if (button_0_pressed != NonExclusiveOldButton0Pressed) {
                if (button_0_pressed == true)
                    event->Type = MOUSE_EVENT_LMB_PRESSED;
                else
                    event->Type = MOUSE_EVENT_LMB_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton0Pressed = button_0_pressed;
                return true;
            }
            else if (button_1_pressed != NonExclusiveOldButton1Pressed) {
                if (button_1_pressed == true)
                    event->Type = MOUSE_EVENT_MMB_PRESSED;
                else
                    event->Type = MOUSE_EVENT_MMB_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton1Pressed = button_1_pressed;
                return true;
            }
            else if (button_2_pressed != NonExclusiveOldButton2Pressed) {
                if (button_2_pressed == true)
                    event->Type = MOUSE_EVENT_RMB_PRESSED;
                else
                    event->Type = MOUSE_EVENT_RMB_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton2Pressed = button_2_pressed;
                return true;
            }
            else if (button_3_pressed != NonExclusiveOldButton3Pressed) {
                if (button_3_pressed == true)
                    event->Type = MOUSE_EVENT_MB4_PRESSED;
                else
                    event->Type = MOUSE_EVENT_MB4_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton3Pressed = button_3_pressed;
                return true;
            }
            else if (button_4_pressed != NonExclusiveOldButton4Pressed) {
                if (button_4_pressed == true)
                    event->Type = MOUSE_EVENT_MB5_PRESSED;
                else
                    event->Type = MOUSE_EVENT_MB5_RELEASED;
                event->Time = GetTickCount() / 1000.0f;
                NonExclusiveOldButton4Pressed = button_4_pressed;
                return true;
            }
        }
    }
    return false;
}
