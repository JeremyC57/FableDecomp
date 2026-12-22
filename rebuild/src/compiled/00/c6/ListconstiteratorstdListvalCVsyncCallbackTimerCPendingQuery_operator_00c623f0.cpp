// CAmbientTrigger::GetContext(CAmbientSource* source) -- the voice context of the source's sound bank: owner, its bank holder at +4, the word there; `this` is not used
// Leaf: ?GetContext@CAmbientTrigger@@QAEPAUCGridListenerLink@@PAVCAmbientSource@@@Z
// Naming (NE3, 2026-12-22): was the stand-in FableRet_c623f0. The twin of the landed CPKVoiceHandle::GetContext 0x00C61CE0: GetHandleTable 0x00C62440 reads the event
//   manager through it (+4, then +0x38) as CPKVoiceHandle::GetEventManager 0x00C61CF0 does, and Schedule 0x00C62400 the delay source at +0x70. Descriptive.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C623F0, thiscall `ret 4`: mov eax,[esp+4] ; mov ecx,[eax] ; mov edx,[ecx+4] ; mov eax,[edx].
#define FABLE_RETAIL_AMBIENT_TRIGGER_SCHEDULE
#include "libpk/CAmbientTrigger.h"
#include "libpk/CAmbientSource.h"

CGridListenerLink* CAmbientTrigger::GetContext(CAmbientSource* source)
{
    return *source->m_pOwner->m_ppBank;
}
