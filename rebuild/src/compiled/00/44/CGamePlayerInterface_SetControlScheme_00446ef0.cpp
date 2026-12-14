#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#ifndef FABLE_MODEL_00446EF0
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
// Flags: /Gr
// Leaf: ?SetControlScheme@CGamePlayerInterface@@QAEXJ@Z
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
class CEnginePrimitivePrepareInfo;
#include "fable_assert.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CControlsDef.h"
#include "engine/CUserProfileManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGlobalDef.h"
#include "engine/CInputTypeKeyboardKeyEvent.h"
#include "engine/CInputTypeMouseButtonEvent.h"
#include "engine/CInputTypeMouseMovementEvent.h"
#include "engine/CInputTypeMouseWheelMovementEvent.h"
#include "engine/CInputTypeMouseWheelMovementUpEvent.h"
#include "engine/CInputTypeMouseWheelMovementDownEvent.h"
#include "engine/CInputTypeXboxPadButtonEvent.h"
#include "engine/CInputTypeXboxPadLeftStickEvent.h"
#include "engine/CInputTypeXboxPadRightStickEvent.h"

#endif
void CGamePlayerInterface::SetControlScheme(long control_scheme_index)
{
    if (control_scheme_index > 0) {
        AssignableSpecialMoveButtons.clear();
        QuickAccessItemButtons.clear();
        ContextSensitiveItemButtons.clear();
        Controls.clear();
        CDefPointer<const CControlsDef> pcontrol_def;
        const CDefinitionManager& def_manager = CGameDefinitionManager::Get();
        if (!def_manager.GetDef(control_scheme_index, &pcontrol_def)) {
            FABLE_RETAIL_ASSERT(false);
        }
        PControlsDef = pcontrol_def;
        ControlsDefIndex = control_scheme_index;

        CDefPointer<const CGlobalDef> pglobal_def = Component.PeekDefinitionManager().GetPGlobalDef();
        bool passive_controls = control_scheme_index == pglobal_def->ControlSchemePC;
        const std::vector<CActionInputControl>& user_controls = CUserProfileManager::Get().GetAssignedInputsPassive();
        const std::vector<CActionInputControl>& controls = user_controls.empty() ? PControlsDef->Controls : user_controls;

        // The debug build uses the VC6 for-scope idiom documented in GOTCHAS.md.
        if (false) {} else for (long c1 = 0; c1 < controls.size(); ++c1) {
            const CActionInputControl& action_input_control = controls[c1];
            if (action_input_control.GameAction != GAME_ACTION_NULL) {
                CCountedPointer<const CInputTypeBase> pinput_type;
                switch (action_input_control.ControllerType) {
                case CONTROLLER_KEYBOARD:
                    pinput_type.Reset(new CInputTypeKeyboardKeyEvent(action_input_control.KeyboardKey, action_input_control.ControlDirection));
                    break;
                case CONTROLLER_MOUSE:
                    if (action_input_control.MouseButton == MOUSE_MOVEMENT)
                        pinput_type.Reset(new CInputTypeMouseMovementEvent);
                    else if (action_input_control.MouseButton == MOUSE_WHEEL_MOVEMENT)
                        pinput_type.Reset(new CInputTypeMouseWheelMovementEvent);
                    else if (action_input_control.MouseButton == MOUSE_WHEEL_MOVEMENT_UP)
                        pinput_type.Reset(new CInputTypeMouseWheelMovementUpEvent);
                    else if (action_input_control.MouseButton == MOUSE_WHEEL_MOVEMENT_DOWN)
                        pinput_type.Reset(new CInputTypeMouseWheelMovementDownEvent);
                    else
                        pinput_type.Reset(new CInputTypeMouseButtonEvent(action_input_control.MouseButton, action_input_control.ControlDirection));
                    break;
                case CONTROLLER_XBOX_PAD:
                    if (action_input_control.XboxButton == XBOX_PAD_LEFT_ANALOGUE_STICK)
                        pinput_type.Reset(new CInputTypeXboxPadLeftStickEvent);
                    else if (action_input_control.XboxButton == XBOX_PAD_RIGHT_ANALOGUE_STICK)
                        pinput_type.Reset(new CInputTypeXboxPadRightStickEvent);
                    else
                        pinput_type.Reset(new CInputTypeXboxPadButtonEvent(action_input_control.XboxButton));
                    break;
                }
                if (!pinput_type.IsNull()) {
                    if (action_input_control.GameAction == GAME_ACTION_ASSIGNABLE_SPECIAL_MOVE)
                        AssignableSpecialMoveButtons.push_back(pinput_type);
                    else if (action_input_control.GameAction == GAME_ACTION_QUICK_ACCESS_ITEM)
                        QuickAccessItemButtons.push_back(pinput_type);
                    else if (action_input_control.GameAction == GAME_ACTION_CONTEXT_SENSITIVE_ITEM)
                        ContextSensitiveItemButtons.push_back(pinput_type);
                    else
                        Controls.Insert(action_input_control.GameAction, pinput_type);
                }
            }
        }
        Controls.Update();
    }
}
