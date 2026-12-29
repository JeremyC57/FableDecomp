// CSoundEventManager::ResumeWaitingEvents(CSample* sample) -- under the module lock (0x0143BB14), every event of the set that waits for the sample's data (@ 0x00C21EE0) resumes (@ 0x00C21A20) until there is none
// Leaf: ?ResumeWaitingEvents@CSoundEventManager@@QAEXPAUCSample@@@Z
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the callees, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11950, 127 bytes, thiscall `ret 4`, EH-framed.
// Identity: the only caller is CStreamCompletionHandler::Process 0x00C26DE0, which passes the sample of the buffer that has been read; libpk/CSoundEventManager.h declares
//   the member. The event set is the member at +0x2C. libpk has no PDB or RTTI; the names are descriptive (was the stand-in
//   CEditControlCentre_00c11950::UpdateAllThemeElements).
// Shape: the loop is peeled (the first lookup before the loop, the test duplicated at the bottom).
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
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::ResumeWaitingEvents(CSample* sample)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CSoundEvent* event = m_events.FindWaitingForData(sample);
    while (event) {
        event->ResumeAfterData(this);
        event = m_events.FindWaitingForData(sample);
    }
}
