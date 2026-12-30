// CSoundEventManager::TraceEvents() -- under the module lock, refreshes the events and then builds the description string of every active event of the pool at +0x5c for the (compiled-out) trace output
// Leaf: ?TraceEvents@CSoundEventManager@@QAEXXZ
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C11CB0 ?UpdateItems@CSoundEventManager@@QAEXXZ (was ?UpdateEvents@CSoundEventManager@@QAEXXZ)
// Flags: /EHsc
// Naming (sweep1, 2026-10-25): libpk class set CSoundEventManager (vtable 0x012B2748) / CSoundEventSet (its +0x2C
//   member) / CSoundEvent (0xB4 bytes, vtable 0x012B3674): the describer 0x00C21040 called by TraceEvents/
//   TracePlaybacks prints "EventId(", "Priority=", "State='Waiting for data'" / "Playing using physical player";
//   the older names of the panel came from propagated labels of the interface.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C12720, 152 bytes (+ int3 padding), __fastcall `ret`, EH-framed.
// Identity: the libpk sound-event manager (vtable 0x012B2748, no RTTI; destructor 0x00C13470 landed as "C3DMesh2", a
//   propagated label): its +0x2c member is the polymorphic event set whose PKCFrallocStatic event pool sits at +0x5c
//   (count +0x60, bounds-checked accessor @ 0x00C13620, 0xb4-byte events; IsActive @ 0x00C20840 = state word +0xac
//   != 0); the describer @ 0x00C21040 returns an MFC-style string by value ("EventId(..), Priority=.., State='..'").
//   The walk runs under the module's scoped lock over the critical section @ 0x0143BB14 (@ 0x00C0FFC0 / 0x00C0FFE0,
//   EH state 0) after the manager's event refresh @ 0x00C11CB0 (landed as CSoundEventManager::UpdateItems). No PDB name set
//   covers libpk: the names are descriptive.
// Shape: the release trace macro leaves the describer call and the temporary's destruction (`push esi ; lea eax,[esp+14h]
//   ; push eax ; call Describe ; lea ecx,[esp+10h] ; call ~CString`, no EH state for the temporary: nothing can throw
//   before its destructor); the walk uses the inline accessors that give retail's esi/edi/ebx assignment (0x00C123B0);
//   the zero index is the state word and the first count test is a memory compare after the refresh call.
// Label correction: the catalog's `Inventory_DebugLogState` is propagated.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_CSOUNDEVENT_EVENT_PASSES
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES
#include "engine/LHA_CEventPlayOptions.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

inline void TraceOutput(const CString&) { }   // the release build's trace sink: compiled out, its argument still built

void CSoundEventManager::TraceEvents()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    UpdateItems();
    for (unsigned long i = 0; i < GetNumEvents(); ++i) {
        CSoundEvent* event = GetEvent(i);
        if (event->IsActive())
            TraceOutput(event->Describe(this));
    }
}
