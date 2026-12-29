// CSoundEventManager::Play(long sound, long flags, const CPKVoiceParams* params) -- EH-framed: under a scoped lock over the library lock @ 0x0143BB14, the entry found out of line with (sound, flags, params, 0) (@ 0x00C12CD0) yields its +0xc word (the voice handle); -1 when nothing was found
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13140, oracle length 122 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; ...
// Naming (naming wave 21, DECISIONS_W20_RESOLVED / chunk 687): the play request CAmbientTrigger::Play 0x00C62530, CAmbientChannel::Update
//   0x00C621B0, the sound loop's Update 0x00C37840 and CAmbientEvent::Trigger 0x00C61D10 call with (sound, 0, &params) on the object at
//   CSoundSystem+0x38 -- the landed CSoundEventManager (ctor 0x00C11D00, vtable 0x012B2748; this body sits in its method range
//   0x00C10C90..0x00C13470 under the same library lock). The manifest label CTCHeroExperience::GetBlockParryReward is propagated.
//   Descriptive (libpk, no PDB); the lookup callee 0x00C12CD0 is named by its address.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c13140 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Play@CSoundEventManager@@QAEJJJPBUCPKVoiceParams@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: retain the shared ambient ABI and pass the original driver payload to StartEvent.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
#include <string.h>
extern PKCCriticalSection g_soundSystemLock;
FABLE_STATIC_ASSERT(offsetof(CSoundEvent,Index)==12);

long CSoundEventManager::Play(long sound,long flags,const CPKVoiceParams* params)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CSoundEvent* event=StartEvent(reinterpret_cast<CDriver*>(sound),flags,params,0);
    long handle=event ? event->Index : -1;
    return handle;
}
