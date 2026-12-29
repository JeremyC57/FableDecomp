// CInputManager::IsEventInQueue(const CInputEvent& event) const -- true when a stored event has the same type and device number as `event` and, for keyboard events, the same character (char kinds 0x0f/0x10) or key
// Leaf: ?IsEventInQueue@CInputManager@@IBE_NABVCInputEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F4D40, 213 bytes, `ret 4`.
// Callees: CInputEvent::GetType @ 0x00A03B40, GetDeviceType @ 0x00A03B50, GetDeviceNumber @ 0x00A03B60, GetKey @
//   0x00A03B70, GetChar @ 0x00A03B80, GetJoystickButton @ 0x00A03B90 (the first three carry the propagated label
//   "CWorld::DrawGetEnvironment", the last "GetCanItemBeQuickAssigned"; the landed IsJoystickEventInQueue 0x009F4C60
//   names them).
// Layout: retail CInputManager (0x80 bytes, 12-byte vectors; GOTCHAS wave 24m): ProcessedEvents +0x04, EventStore +0x10,
//   NoStoredEvents +0x1c; CInputEvent (Ego_r.pdb, 0x34 bytes).
// Shape: the stored element is the STLport `*(begin() + i)` re-reading the vector's first pointer at every access (the
//   byte offset strength-reduced in ebx, the index in the frame), so the test is written in the loop body (a predicate
//   taking the element by reference caches it); joystick and mouse events match on type and device alone; keyboard
//   events compare the character (kinds 0x0f/0x10) or the key; `case 3: return true;` shares one `dec eax ; je` with the
//   default.
#define FABLE_RETAIL_CINPUTMANAGER_UPDATE_PASS29
#define FABLE_RETAIL_CINPUTMANAGER_EVENTQUEUE
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_CINPUTEVENT_GETCHAR
#define FABLE_RETAIL_CINPUTEVENT_DEVICETYPE
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#include "boost/scoped_ptr.h"
#include "engine/CInputEventPackage.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CCountedPointer.h"
#include "engine/CMouse.h"
#include "engine/CKeyboard.h"
#include "engine/CJoystick.h"
#include "engine/CInputManager.h"

bool CInputManager::IsEventInQueue(const CInputEvent& event) const
{
    for (long i = 0; i < NoStoredEvents; ++i) {
        if (EventStore[i].GetType() == event.GetType() && EventStore[i].GetDeviceNumber() == event.GetDeviceNumber()) {
            switch (event.GetDeviceType()) {
            case 1:
                return true;
            case 2:
                if (event.GetType() == 0x0f || event.GetType() == 0x10) {
                    if (event.GetChar() == EventStore[i].GetChar())
                        return true;
                } else {
                    if (event.GetKey() == EventStore[i].GetKey())
                        return true;
                }
                break;
            case 3:
                return true;
            }
        }
    }
    return false;
}
