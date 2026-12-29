// CInputManager::IsKeyboardEventInQueue -- search a keyboard template and copy the matched event
// Leaf: ?IsKeyboardEventInQueue@CInputManager@@QBE_NW4EInputEventType@@W4EInputKey@@AAVCInputEvent@@@Z
// Retail 009F50A0 length201. CInputEvent (0x34 bytes) and CInputManager (0x80) are the shared headers.
// Calls event ctor A04410, setters A03BF0/A03C20/A03C50, search 9F4D40, dtor A03B30.
// Literal double 0.0 = native pool 0122ED70. PDB method signatures are const-qualified.
#define FABLE_RETAIL_CINPUTEVENT_KEYBOARD_SETTERS
#define FABLE_RETAIL_CINPUTMANAGER_EVENTQUEUE
#define FABLE_RETAIL_CINPUTMANAGER_KEYBOARDQUEUE
#include "engine/CInputEvent.h"
#include "engine/CInputManager.h"

bool CInputManager::IsKeyboardEventInQueue(EInputEventType type,EInputKey key,CInputEvent& event) const {
    CInputEvent search;
    switch(type) {
    case IE_KEY_PRESSED: search.SetAsKeyboardKeyPressed(key,0.0); break;
    case IE_KEY_HELD: search.SetAsKeyboardKeyHeld(key,0.0,0.0); break;
    case IE_KEY_RELEASED: search.SetAsKeyboardKeyReleased(key,0.0,0.0); break;
    }
    if(IsEventInQueue(search)==true) { event=search; return true; }
    return false;
}