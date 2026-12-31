// CKeyboard::ProcessMaintainedEventsFromEvent(const CInputEvent& event) -- a key-down event (type 1) appends a maintained "key held" event; a key-up (type 3) erases every held event (type 2) of that key
// Leaf: ?ProcessMaintainedEventsFromEvent@CKeyboard@@IAEXPBVCInputEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A669E0, length 212 bytes (`ret 4`).
// Callees: CInputEvent::GetType @ 0x00A03B40 (labelled CWorld::DrawGetEnvironment), CInputEvent::GetKey @ 0x00A03B70,
// CInputEvent::SetAsKeyboardKeyHeld(EInputKey, double, double) @ 0x00A03C20, list<CMaintainedEvent>::insert(iterator) @ 0x009E4A20
// (default-constructed value, iterator returned by hidden pointer), free @ 0x00BFEA14 (the node), the element's virtual destructor (slot 0).
// Layout: the engine header CKeyboard.h gives MaintainedEventsList at +0x340C as a 12-byte PDB list; retail's list is the one-word
// sentinel pointer used by the landed 0x00A66880/0x00A668E0, so `this` is modelled locally with the PDB member names.
// CMaintainedEvent is a CBaseClass (vptr at +0) with Event at +4 (node +0x0C); CInputEvent::StartTime is +0x30.
// Shape: the discarded insert result is homed in the dead `event` argument slot (`lea edx,[esp+18h]`); the by-value iterator has a user
// copy ctor so it is built in the argument area; back() is head->prev; the erase is inlined (unlink, virtual dtor, free) with no size count.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENT_KEYBOARD_SETTERS
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#define FABLE_RETAIL_CKEYBOARD
#include "engine/CKeyboard.h"

void CKeyboard::ProcessMaintainedEventsFromEvent(const CInputEvent* event)
{
    if (event->GetType() == IE_KEY_PRESSED) {
        MaintainedEventsList.push_back();
        MaintainedEventsList.back().Event.SetAsKeyboardKeyHeld(event->GetKey(), event->StartTime, event->StartTime);
        return;
    }
    if (event->GetType() == IE_KEY_RELEASED) {
        std::list<CMaintainedEvent>::iterator it = MaintainedEventsList.begin();
        while (it != MaintainedEventsList.end()) {
            if (it->Event.GetType() == IE_KEY_HELD) {
                if (it->Event.GetKey() == event->GetKey())
                    it = MaintainedEventsList.erase(it);
                else
                    ++it;
            }
        }
    }
}
