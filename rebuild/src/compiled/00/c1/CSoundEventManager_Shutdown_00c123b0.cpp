// CSoundEventManager::StopAllEvents() -- under the module lock, stops every active event of the pool at +0x5c (handing it the manager), then detaches every listener the event set at +0x2c still yields (its virtual slot 11, re-queried after each detach)
// Leaf: ?StopAllEvents@CSoundEventManager@@UAEXXZ
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Naming (sweep1, 2026-10-25): libpk class set CSoundEventManager (vtable 0x012B2748) / CSoundEventSet (its +0x2C
//   member) / CSoundEvent (0xB4 bytes, vtable 0x012B3674): the describer 0x00C21040 called by TraceEvents/
//   TracePlaybacks prints "EventId(", "Priority=", "State='Waiting for data'" / "Playing using physical player";
//   chunk 431/435's CPanel/CPanelItem names came from propagated UI labels; this row drops the address suffix of its
//   class names (renamed from 00/c1/CSoundEventManager00c123b0_Shutdown_00c123b0.cpp).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C123B0, 171 bytes (+ int3 padding), __fastcall `ret`, EH-framed.
// Identity: the libpk sound-event manager (vtable 0x012B2748, no RTTI; destructor 0x00C13470 landed as "C3DMesh2", a
//   propagated label): its +0x2c member is the polymorphic event set whose PKCFrallocStatic event pool sits at +0x5c
//   (count +0x60, bounds-checked accessor @ 0x00C13620, 0xb4-byte events); an event's state word is +0xac (IsActive
//   @ 0x00C20840 = state != 0, IsPlayingPhysical @ 0x00C20F20 = state 6, IsPlayingVirtual @ 0x00C20F40 = state 5: the
//   describer @ 0x00C21040 prints "EventId(..), Priority=.., State='Playing using physical/virtual player'"). The
//   whole walk runs under the module's scoped lock over the critical section @ 0x0143BB14 (@ 0x00C0FFC0 /
//   0x00C0FFE0, EH state 0). No PDB name set covers libpk: the classes are named by address, names descriptive.
// Callers: vtable 0x012B2748 slot 19 (0x012B2794) and the destructor 0x00C13470 (under its own lock). Callees: Stop
//   @ 0x00C21620, the listener's Detach @ 0x00C26580 (the landed UnbindKey 0x00C12520 uses the same pair).
// Shape: the walk goes through inline manager accessors (`GetNumEvents()`, `GetEvent(i)` over the pool): with them
//   VC7.1 gives `this` esi, the index edi and the event ebx (the plain `m_events.Get(i)` form, also with the Get body
//   in the TU, gives this edi / index ebx / event esi); the count is re-read each pass, the pool address sits in ebp,
//   ebx/ebp are pushed inside the guarded block, `lea esp,[esp]` aligns the loop; the listener loop loads the set's
//   vtable before forming its address (`mov eax,[esi+2Ch] ; lea edi,[esi+2Ch]`).
// Label correction: the catalog's `C3DMesh2_OnDestructorCleanup` is propagated.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?Shutdown@CSoundEventManager@@QAEXXZ. It is slot 19 of the table 0x012B2748, and the slot has this name in the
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

void CSoundEventManager::StopAllEvents()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    for (unsigned long i = 0; i < GetNumEvents(); ++i) {
        CSoundEvent* event = GetEvent(i);
        if (event->IsActive())
            event->Stop(this);
    }
    for (CPooledResource* resource = m_events.GetFirst(); resource; resource = m_events.GetFirst())
        resource->Deactivate(this);
}
