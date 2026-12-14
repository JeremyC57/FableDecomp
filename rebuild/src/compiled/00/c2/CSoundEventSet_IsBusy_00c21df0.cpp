// CSoundEventSet::TakeFreeEvent() -- pop the next free event from the set's free-event pool at +0x30 (its virtual slot 1); returns the event or 0 when the pool is exhausted
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C21DF0, 8 bytes: `add ecx,30h ; mov eax,[ecx] ; jmp [eax+4]` (a no-argument virtual call on a
//   member object: the this-adjust comes first; with an argument VC7.1 loads the vptr from [ecx+N] first, as 0x00C465B0 shows).
// Library: libpk audio (no PDB / RTTI): descriptive names, the landed spelling of this address (CSoundEventManager::OnKey 0x00C11F00
//   calls it three times, UpdateItems 0x00C11CB0's model declares it). The catalog label `CIsThingAlive::operator()` is propagated
//   across byte-identical bodies (0x00C21E50 / 0x00C21F20 are the same shape on other members); reloc_bindings still carries the
//   stale `?TakeFreeEvent@CPanelItemSet@@QAEJXZ` (NAME_FIXES.tsv).
// Callee: the pool at +0x30 is built by the CSoundEventSet ctor 0x00C222D0 (`lea ecx,[esi+30h] ; call 0x00C239B0`, vtable
//   0x012B3A94: slot 0 the deleting destructor 0x00C22840, slot 1 0x00C23BE0 = `if (!m_freeCount) return 0; return
//   m_items[index()], --m_freeCount`). The descriptive name `TakeFreeEvent` undersells it (it hands back a free event; OnKey returns
//   it), but it is the established spelling: see NOTES.md.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c21df0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?TakeFreeEvent@CSoundEventSet@@QAEPAUCSoundEvent@@XZ
// Flags: /O2 /Oy /W3
// Descriptive: The +0x30 fixed event pool returns an event pointer from Take, slot 1.
#define FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_C3DVECTOR
#include "libpk/CPKVoiceParams.h"
#include "libpk/CSoundEventManager.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Events)==0x30);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_nextId)==0x88c);

CSoundEvent* CSoundEventSet::TakeFreeEvent()
{
    return Events.Take();
}
