// _global::GetActionName(const CActionInputControl& control, CWideString& name, bool shortName) -- the display name of an action's bound control: localised mouse-button / special-key text, the keyboard's own key name, or a fallback; true when a real name was produced
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00446720, 732 bytes of code + the 12-entry mouse-button jump table at 0x004469FC
// (row 784), `ret 4`: /Gr __fastcall (control in ecx, name in edx, shortName on the stack) as the landed callers declare it
// (NUISystem::CKeyRedefiner::UpdateKeyText 0x00557A10, NPlayerGui::CDrawQuestInfo::AddTick 0x0064FB47).
// Callees: CCharString() 0x0099E4B0 / operator=(const char*) 0x0099EFE0 / operator!=(const char*) 0x0099E960 / dtor 0x0099EAE0,
// NGameText::CDataBank::GetTextBySymbol 0x009C95E0 (game bank CMainGameComponent::Get() 0x013B86A0 +0x14, else the front end's
// 0x013B871C +0x60), CWideString::operator=(const CWideString&) 0x0099B7D0 / operator=(const wchar_t*) 0x0099B800 /
// operator!=(const wchar_t*) 0x0099B150 / dtor 0x0099B510, GFGetSystemManager 0x009A4EC0 -> PInputManager (+0x58) ->
// PKeyboard (+0x28) -> GetKeyName (vtable slot 4; ?GetKeyName@CKeyboard@@UBE_NW4EInputKey@@AAVCWideString@@@Z).
// Layout: Ego_r.pdb CActionInputControl (ControllerType +4, KeyboardKey +8, MouseButton +0x10), enums EControllerType /
// EMouseButtonControl (PC adds buttons 4..8 as 8..12 after MOUSE_WHEEL_MOVEMENT_DOWN); keys are DirectInput codes.
// Shape: switch on the controller type in enum order (VC7.1 lays out the mouse case as the dec-chain fall-through, then the
// keyboard case, the shared `name = L"NULL"; return false;` and the Xbox case last); the keyboard tag lives in the dead
// shortName slot; every mouse case's `tag = ...` call is cross-jumped into one.  Jump-table pairing verified by hand:
// 1 LMB, 2 RMB, 3 MMB, 4 MOVEMENT, 5 WHEEL, 6 WHEEL_UP, 7 WHEEL_DOWN, 8..12 MB4..MB8 -> the same block offsets as retail.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF229 (2026-11-22, q12616): 0x013B871C is ?m_pNewFrontendGameComponent@CNewFrontendGameComponent@@0PAV1@A (private static) read
//   through the header's inline CNewFrontendGameComponent::Get() (FableWin.pdb ?Get@CNewFrontendGameComponent@@SIPAV1@XZ), the bank
//   (m_pTextBank +0x60) through GetTextBank() (FableWin.pdb ?GetTextBank@CNewFrontendGameComponent@@QBEABVCDataBank@NGameText@@XZ), as
//   0x0041CFB2 does; was the row-local CNewFrontendGameComponent model and the stand-in ?g_pNewFrontendGameComponent@@3PAVCNewFrontendGameComponent@@A.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00446720 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
