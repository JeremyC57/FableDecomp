// CSoundEventManager::EventStop(unsigned int handle) -- under the library's lock, looks the event up by its number and tells it to stop, then gives the waiting events their turn
// Leaf: ?EventStop@CSoundEventManager@@UAEXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C11330, 116 bytes, thiscall, `ret 4`, EH frame (the lock).
// Name: slot 22 (+88) of the class table 0x012B2748; LHA::CEngine in Ego_r.pdb and FableWin.pdb has `void EventStop(unsigned)` there. The class is libpk's own,
//   its name is descriptive; the basis is in rebuild/oracles/descriptive_names.tsv.
// Callees: PKCProtectionInstance 0x00C0FFC0 / 0x00C0FFE0 over the lock 0x0143BB14, CSoundEventSet::FindInChildThenSelf 0x00C21E20 on the set at +0x2C (the name
//   that 0x00C11520 uses for it), slot 1 of the event, CSoundEventManager::AssignPendingItems 0x00C10CD0.
// Sibling: EventRelease 0x00C114B0 does the same with slot 4 and without the last call.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_ASSIGN_PENDING
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventSet.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::EventStop(unsigned int handle)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CSoundEvent* event = reinterpret_cast<CSoundEventSet*>(EventSetStorage)->FindInChildThenSelf(handle);   // the shared class gives the set as bytes in this branch
    if (event) {
        event->EventStop(this);
        AssignPendingItems();
    }
}
