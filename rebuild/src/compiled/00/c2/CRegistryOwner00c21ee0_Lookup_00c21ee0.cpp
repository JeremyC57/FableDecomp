// CSoundEventSet::FindWaitingForData(long key) -- hand the key (a local homed in its own argument slot, by address) to the registry object at +0x108 through its virtual slot 17
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C21EE0, length 32 bytes.
// The chunk label "CIsThingAlive::operator()" is propagated; named by its effect. Shape: `mov [esp+4],eax` (the key copied into its slot), `add ecx,108h`, `ret 4`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c21ee0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?FindWaitingForData@CSoundEventSet@@QAEPAUCSoundEvent@@PAUCSample@@@Z
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the name, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Flags: /O2 /Oy /W3
// Descriptive: libpk method. See PROOF.md.
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForData)==0x108);

CSoundEvent* CSoundEventSet::FindWaitingForData(CSample* sample)
{
    CSample* key = sample;
    return WaitingForData.FindBySample(&key);
}
