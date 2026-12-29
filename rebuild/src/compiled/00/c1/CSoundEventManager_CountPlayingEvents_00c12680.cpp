// CSoundEventManager::GetPlayingEventCount() -- under the module lock, counts the active events of the pool at +0x5c that are playing on a physical or a virtual player
// Leaf: ?GetPlayingEventCount@CSoundEventManager@@UAEIXZ
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Naming (sweep1, 2026-10-25): libpk class set CSoundEventManager (vtable 0x012B2748) / CSoundEventSet (its +0x2C
//   member) / CSoundEvent (0xB4 bytes, vtable 0x012B3674): the describer 0x00C21040 called by TraceEvents/
//   TracePlaybacks prints "EventId(", "Priority=", "State='Waiting for data'" / "Playing using physical player";
//   chunk 431/435's CPanel/CPanelItem names came from propagated UI labels; this row drops the address suffix of its
//   class names (renamed from 00/c1/CSoundEventManager00c12680_CountPlayingEvents_00c12680.cpp).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C12680, 159 bytes (+ int3 padding), __fastcall `ret`, EH-framed.
// Identity: the libpk sound-event manager (vtable 0x012B2748, no RTTI; destructor 0x00C13470 landed as "C3DMesh2", a
//   propagated label): its +0x2c member is the polymorphic event set whose PKCFrallocStatic event pool sits at +0x5c
//   (count +0x60, bounds-checked accessor @ 0x00C13620, 0xb4-byte events); an event's state word is +0xac (IsActive
//   @ 0x00C20840 = state != 0, IsPlayingPhysical @ 0x00C20F20 = state 6, IsVirtualPlayback @ 0x00C20F40 = state 5: the
//   describer @ 0x00C21040 prints "EventId(..), Priority=.., State='Playing using physical/virtual player'"). The
//   whole walk runs under the module's scoped lock over the critical section @ 0x0143BB14 (@ 0x00C0FFC0 /
//   0x00C0FFE0, EH state 0). No PDB name set covers libpk: the classes are named by address, names descriptive.
// Caller: vtable 0x012B2748 slot 31 (0x012B27C4).
// Shape: the walk goes through inline manager accessors (`GetNumEvents()`, `GetEvent(i)`) and an inline
//   `IsPlaying()` (physical || virtual): the plain `m_events.Get(i)` form swaps the index and event registers (esi/edi).
//   The count is a frame word (`mov [esp+8],esi` with the zero index, `inc dword ptr [esp+10h]` in the loop: all
//   four callee-saved registers hold this, the index, the pool and the event) read back after the lock destructor;
//   `a && (b || c)` gives the je/jne/je chain into the shared increment.
// Label correction: the catalog's `Inventory_CountEquippedItems` is propagated.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?CountPlayingEvents@CSoundEventManager@@QAEJXZ. It is slot 31 of the table 0x012B2748, and the slot has this name in the
//   class record of LHA::CEngine in both PDBs (libpk/CSoundEventManager.h). The classes come from the shared headers.
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG      // the element type as the pool's Get 0x00C13620 has it
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_CHECK_EXISTING_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_CSOUNDEVENTSET_FINDWITHFIELD
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_KEYFIELDS
#define FABLE_RETAIL_CSOUNDEVENT_ISACTIVE
#define FABLE_RETAIL_CSOUNDEVENT_STATE_TESTS
#define FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE
#include "engine/LHA_CEventPlayOptions.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CPooledResource.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

unsigned int CSoundEventManager::GetPlayingEventCount()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    unsigned int count = 0;
    for (unsigned long i = 0; i < GetNumEvents(); ++i) {
        CSoundEvent* event = GetEvent(i);
        if (event->IsActive() && (event->IsPlayingPhysical() || event->IsVirtualPlayback()))
            ++count;
    }
    return count;
}
