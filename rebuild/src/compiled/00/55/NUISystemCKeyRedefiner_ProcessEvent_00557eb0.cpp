// NUISystem::CKeyRedefiner::ProcessEvent(EEvent event) -- while this redefiner is the selected one, turn a key press (event 0x21: Escape-code 1 cancels, a redefinable key becomes a keyboard control) or a mouse event (0x1a/0x1b/0x23/0x26..0x2a -> mouse buttons 1/2/3/8..12) into a control for the first action, redefine it and drop the selection; anything else goes to CClickable::ProcessEvent
// Leaf: ?ProcessEvent@CKeyRedefiner@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00557EB0, length 440 bytes + a 9-entry jump table and 17-byte index table
//   (`ret 4`). Vtable slot 1 of the event-receiver base at +4: `this` is the full object + 4 (`lea ecx,[esi-4]` for the
//   primary-base calls), as the CMenuEntry::ProcessEvent row of this chunk (0x0053D200).
// Callees: CManager::GetInstance 0x0041E5F2 (slot 13 +0x34: the last key code, unsigned short; slot 4 +0x10: focus
//   control), CKeyRedefiner::CancelSelection 0x00557BD0 / IsRedefinableKey(EInputKey) const 0x00557960 / Redefine(const
//   CActionInputControl&, bool) 0x00557D20 / UpdateKeyText 0x00557A10 (all landed), CClickable::ProcessEvent 0x0055AD60;
//   the control base's slots 3 (mode) and 4 (state) as the landed CancelSelection.
// Layout: CActionInputControl (28 bytes) and the retail CKeyRedefiner offsets (Actions list sentinel +0x19c, Definition
//   +0x1a4) as the landed CKeyRedefiner::Redefine 0x00557D20; the selected-redefiner global 0x013B8AC8 as the landed
//   CancelSelection. Flag 0x013B864F (IsRedefinableKey's key-58 gate).
// Shape: the key code stays in edx across IsRedefinableKey because its body (landed 0x00557960) is defined above under
//   `#pragma auto_inline(off)`, so VC7.1 knows it leaves edx alone; CancelSelection is called out of line for key 1 and
//   its body is inlined after Redefine (the forceinline EndSelection twin).
// Option S owner (NF497, 2026-11-29): the retail TU ui_key_redefiner.obj (Ego_r.pdb / FableWin.pdb) holds IsRedefinableKey 0x00557960
//   and ProcessEvent 0x00557EB0; this file holds both bodies in retail address order, and the thin row 0x00557960 includes it.
// Naming (NF497): the 0x00557960 helper is Ego_r.pdb / FableWin.pdb ?IsRedefinableKey@CKeyRedefiner@NUISystem@@ABE_NW4EInputKey@@@Z
//   (private, const; Ego_r ui_key_redefiner.obj, 175 bytes, the landed body's size), not the descriptive CanRedefineAction;
//   EInputKey is engine/CInputEvent.h's Ego_r.pdb enum (the call casts the key code; the object is unchanged).
#include "fable_compiler.h"
#include "engine/CInputEvent.h"                    // enum EInputKey (Ego_r.pdb)
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_ACTION_NAME_PASS33            // the enumerators of EControllerType and EMouseButtonControl
#include "engine/CActionInputControl.h"
extern bool GDisableCapsLock;                      // 0x013B864F ?GDisableCapsLock@@3_NA (Ego_d.pdb)
namespace NUISystem {
enum EEvent { EVENT_KEY = 0x21 };
struct ActionNode {
    ActionNode* _M_next;
    ActionNode* _M_prev;
    long        _M_data;
};
struct CComponentVirtuals {
    virtual void v00();
};
struct CEventReceiver {                            // the second base (vptr at +4)
    virtual void v00();
    virtual void ProcessEvent(EEvent event);       // slot 1
    virtual void v02();
    virtual void SetMode(long mode);               // slot 3 (+0x0c)
    virtual void SetState(long state);             // slot 4 (+0x10)
};
class CManager { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void SetFocusControl(CEventReceiver* control);   // slot 4 (+0x10)
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual unsigned short GetLastKey();           // slot 13 (+0x34) (descriptive)
    static CManager* __fastcall GetInstance();   // 0x0041E5F2
};
class CClickable : public CComponentVirtuals, public CEventReceiver {
public:
    virtual void ProcessEvent(EEvent event);       // 0x0055AD60
};
class CKeyRedefiner : public CClickable {
public:
    unsigned char       _pad008[0x19c - 0x08];
    ActionNode*         Actions;                   // +0x19c
    long                SubType;                   // +0x1a0
    CActionInputControl Definition;                // +0x1a4
    private:
    static CKeyRedefiner* PActiveRedefiner;        // 0x013B8AC8
    protected:
    void CancelSelection();
    public:
                        // 0x00557BD0
    private:
    bool IsRedefinableKey(EInputKey key) const;    // 0x00557960
    public:
    private:
    void Redefine(const CActionInputControl& control, bool notify);   // 0x00557D20
    void UpdateKeyText();
    public:
                          // 0x00557A10
    virtual void ProcessEvent(EEvent event);
    FABLE_FORCEINLINE void EndSelection()              // the body of CancelSelection, inlined at the end of a redefinition
    {
        if (PActiveRedefiner == this) {
            PActiveRedefiner = 0;
            UpdateKeyText();
            SetState(0x21);
            SetMode(0x19);
            CManager::GetInstance()->SetFocusControl(this);
        }
    }
};

#pragma auto_inline(off)
bool CKeyRedefiner::IsRedefinableKey(EInputKey key) const   // 0x00557960 (the landed body)
{
    switch (key) {
    case 1: case 89: case 90: case 91: case 98: case 118: case 119:
        return false;
    case 58:
        if (!GDisableCapsLock)
            break;
        return false;
    default:
        break;
    }
    return true;
}
#pragma auto_inline(on)

void CKeyRedefiner::ProcessEvent(EEvent event)
{
    CActionInputControl control;
    control.GameAction = (EGameAction)Actions->_M_next->_M_data;
    control.ControllerType = CONTROLLER_NONE;
    control.ControlDirection = Definition.ControlDirection;
    if (PActiveRedefiner == this) {
        switch (event) {
        case EVENT_KEY:
            {
                long key = CManager::GetInstance()->GetLastKey();
                if (key == 1) {
                    CancelSelection();
                    return;
                }
                if (IsRedefinableKey((EInputKey)key)) {
                    control.ControllerType = CONTROLLER_KEYBOARD;
                    control.KeyboardKey = (EInputKey)key;
                }
            }
            break;
        case 0x1a: control.ControllerType = CONTROLLER_MOUSE; control.MouseButton = MOUSE_BUTTON_LEFT_CONTROL; break;
        case 0x1b: control.ControllerType = CONTROLLER_MOUSE; control.MouseButton = MOUSE_BUTTON_RIGHT_CONTROL; break;
        case 0x23: control.ControllerType = CONTROLLER_MOUSE; control.MouseButton = MOUSE_BUTTON_MIDDLE_CONTROL; break;
        case 0x26: control.ControllerType = CONTROLLER_MOUSE; control.MouseButton = MOUSE_BUTTON_4_CONTROL; break;
        case 0x27: control.ControllerType = CONTROLLER_MOUSE; control.MouseButton = MOUSE_BUTTON_5_CONTROL; break;
        case 0x28: control.ControllerType = CONTROLLER_MOUSE; control.MouseButton = MOUSE_BUTTON_6_CONTROL; break;
        case 0x29: control.ControllerType = CONTROLLER_MOUSE; control.MouseButton = MOUSE_BUTTON_7_CONTROL; break;
        case 0x2a: control.ControllerType = CONTROLLER_MOUSE; control.MouseButton = MOUSE_BUTTON_8_CONTROL; break;
        }
        if (control.ControllerType != 0) {
            Redefine(control, true);
            EndSelection();
            return;
        }
    }
    CClickable::ProcessEvent(event);
}
}