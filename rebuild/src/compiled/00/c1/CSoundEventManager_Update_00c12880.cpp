// Leaf: ?Update@CSoundEventManager@@QAEXXZ
// CSoundEventManager::Update() -- EH-framed per-tick update under a scoped lock over the global @ 0x0143BB14: every active event of the pool at +0x5c (count at +0x60, accessor @ 0x00C13620, CSoundEvent::IsActive @ 0x00C20840) is applied with `this` and the flags at +0x7c8 (@ 0x00C21A50); then the flags are cleared, the pending events assigned (AssignPendingItems @ 0x00C10CD0), the step @ 0x00C12040 run and the owned part at +0x7bc finished (@ 0x00C1C6A0)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C21A50 ?Update@CSoundEvent@@QAEXPAUCSoundEventManager@@K@Z (was ?Apply@CSoundEvent@@QAEXPAUCSoundEventManager@@K@Z)
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): CAudioOwner -> CSoundSystem, the one class name for vtable 0x012B1E24 (the libpk sound system CreateSoundSystem_00c096e0 0x00C096E0 returns and the landed CSoundManagerLH ctor 0x00A3EF00 drives; descriptive, libpk has no PDB).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C12880, oracle length 179 bytes. Built under /EHsc.
// Retail bytes:  ... loop: push edi ; mov ecx,ebp ; call PKCFrallocStatic<CSoundEvent>::Get ; mov ebx,eax ; mov ecx,ebx ; call IsActive ; test eax,eax ; je next ; mov eax,[esi+7C8h] ; push eax ; push esi ; mov ecx,ebx ; call CSoundEvent::Update ; next: mov eax,[esi+60h] ; inc edi ; cmp edi,eax ; jb loop ; pop ebp ; pop ebx ; done: mov ecx,esi ; mov dword ptr [esi+7C8h],0 ; call AssignPendingItems ; mov ecx,esi ; call UpdateReverb ; mov ecx,[esi+7BCh] ; call CAudioResources::Update ; ...
// Naming (sweep1, 2026-10-25): was landed as _unattributed::CSoundEventManager::Reset (manifest
//   "CV_BordelloScript_OnExitBrothel", propagated); descriptive (no PDB covers this library). `this` is the libpk
//   CSoundEventManager (chunk 433/434; vtable 0x012B2748): the 0xb4-byte event pool at +0x5c / +0x60 with the
//   bounds-checked accessor 0x00C13620 and CSoundEvent::IsActive 0x00C20840 (`state != 0`, the +0xac state word) is
//   the one the landed UpdateItems 0x00C11CB0 / CountPlayingEvents 0x00C12680 walk; 0x00C10CD0 is the landed
//   CSoundEventManager::AssignPendingItems; +0x7c8 is the flag word in which MarkGainChanged 0x00C11180 sets a bit. Its caller
//   is the audio owner's per-tick CSoundSystem::Update 0x00C091F0 (on the owner's +0x38 manager). +0x7bc
//   holds the CAudioResources.
#define FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES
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
#include "libpk/CAudioResources.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::Update()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    for (unsigned long i = 0; i < GetNumEvents(); ++i) {
        CSoundEvent* event = GetEvent(i);
        if (event->IsActive())
            event->Update(this, Member7c8);
    }
    Member7c8 = 0;
    AssignPendingItems();
    UpdateReverb();
    Resources->Update();
}
