// Leaf: ?GetActionName@CGamePlayerInterface@@SI_NABVCActionInputControl@@AAVCWideString@@_N@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_ACTION_NAME_PASS33
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CKEYBOARD
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_GETACTIONNAME
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "boost/scoped_ptr.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CKeyboard.h"
#include "engine/CInputManager.h"
#include "engine/CSystemManager.h"
#include "engine/CActionInputControl.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/CNewFrontendGameComponent.h"

bool __fastcall CGamePlayerInterface::GetActionName(
        const CActionInputControl& control, CWideString& name, bool shortName)
{
    switch (control.ControllerType) {
    case CONTROLLER_XBOX_PAD:
        name = L"Assigned to Xbox pad - bugger";
        return false;
    case CONTROLLER_KEYBOARD:
        if (control.KeyboardKey != KB_NULL) {
            CCharString symbol;
            switch (control.KeyboardKey) {
            case KB_LSHIFT: symbol = "TEXT_GUI_KEY_LEFTSHIFT"; break;
            case KB_RSHIFT: symbol = "TEXT_GUI_KEY_RIGHTSHIFT"; break;
            case KB_SPACE: symbol = "TEXT_GUI_KEY_SPACE"; break;
            }
            if (symbol != "") {
                if (CMainGameComponent::Get())
                    name = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol(symbol);
                else if (CNewFrontendGameComponent::Get())
                    name = CNewFrontendGameComponent::Get()->GetTextBank().GetTextBySymbol(symbol);
                return true;
            }
            if (GFGetSystemManager()->GetInputManager()->GetKeyboard().GetKeyName(control.KeyboardKey, name))
                return true;
        }
        break;
    case CONTROLLER_MOUSE: {
        CCharString symbol;
        switch (control.MouseButton) {
        case MOUSE_BUTTON_LEFT_CONTROL: symbol = shortName ? "TEXT_GUI_CONTROL_LMB_ABBREVIATED" : "TEXT_GUI_CONTROL_LMB"; break;
        case MOUSE_BUTTON_RIGHT_CONTROL: symbol = shortName ? "TEXT_GUI_CONTROL_RMB_ABBREVIATED" : "TEXT_GUI_CONTROL_RMB"; break;
        case MOUSE_BUTTON_MIDDLE_CONTROL: symbol = shortName ? "TEXT_GUI_CONTROL_MMB_ABBREVIATED" : "TEXT_GUI_CONTROL_MMB"; break;
        case MOUSE_BUTTON_4_CONTROL: symbol = shortName ? "TEXT_GUI_CONTROL_MB4_ABBREVIATED" : "TEXT_GUI_CONTROL_MB4"; break;
        case MOUSE_BUTTON_5_CONTROL: symbol = shortName ? "TEXT_GUI_CONTROL_MB5_ABBREVIATED" : "TEXT_GUI_CONTROL_MB5"; break;
        case MOUSE_BUTTON_6_CONTROL: symbol = shortName ? "TEXT_GUI_CONTROL_MB6_ABBREVIATED" : "TEXT_GUI_CONTROL_MB6"; break;
        case MOUSE_BUTTON_7_CONTROL: symbol = shortName ? "TEXT_GUI_CONTROL_MB7_ABBREVIATED" : "TEXT_GUI_CONTROL_MB7"; break;
        case MOUSE_BUTTON_8_CONTROL: symbol = shortName ? "TEXT_GUI_CONTROL_MB8_ABBREVIATED" : "TEXT_GUI_CONTROL_MB8"; break;
        case MOUSE_MOVEMENT: symbol = "TEXT_GUI_CONTROL_MOUSE_MOVEMENT"; break;
        case MOUSE_WHEEL_MOVEMENT: symbol = "TEXT_GUI_CONTROL_MOUSE_WHEEL"; break;
        case MOUSE_WHEEL_MOVEMENT_UP: symbol = "TEXT_GUI_CONTROL_MOUSE_WHEEL_UP"; break;
        case MOUSE_WHEEL_MOVEMENT_DOWN: symbol = "TEXT_GUI_CONTROL_MOUSE_WHEEL_DOWN"; break;
        default: symbol = ""; break;
        }
        if (symbol != "") {
            if (CMainGameComponent::Get())
                name = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol(symbol);
            else if (CNewFrontendGameComponent::Get())
                name = CNewFrontendGameComponent::Get()->GetTextBank().GetTextBySymbol(symbol);
            if (name != L"")
                return true;
        }
        return false;
    }
    }
    name = L"NULL";
    return false;
}
