// CSoundEventManager::DetachBuffer(CStreamBuffer* buffer) -- under the library's lock, restarts every event of the pool that plays from this stream buffer
// Leaf: ?DetachBuffer@CSoundEventManager@@QAEXPAUCStreamBuffer@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C12270, 134 bytes, EH frame (the lock).
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; push edi ; mov edi,ecx ; push offset g_lock ; lea ecx,[esp+0Ch] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[edi+60h] ; xor esi,esi ; cmp eax,esi ; mov [esp+18h],esi ; jbe done ; push ebx ; push ebp ; mov ebp,[buffer] ; lea ebx,[edi+5Ch] ; loop: push esi ; mov ecx,ebx ; call PKCFrallocStatic<CSoundEvent>::Get ; cmp [eax+0A4h],ebp ; jne next ; push edi ; mov ecx,eax ; call CSoundEvent::Restart ; next: mov eax,[edi+60h] ; inc esi ; cmp esi,eax ; jb loop ; pop ebp ; pop ebx ; done: lea ecx,[esp+8] ; mov dword ptr [esp+18h],-1 ; call ~PKCProtectionInstance ; ...
// Name: descriptive (libpk is in no PDB name set and has no RTTI); the caller, the pool's handler 0x00C22080, comes here before it releases and deletes the buffer.
// Callees: PKCFrallocStatic<CSoundEvent>::Get 0x00C13620 on the pool at +0x5C, CSoundEvent::Restart 0x00C21700.
// Shape: the count at +0x60 is read again for every event; ebx and ebp are saved on the path of the loop only.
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
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::DetachBuffer(CStreamBuffer* buffer)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    for (unsigned long i = 0; i < m_events.Events.m_count; ++i) {
        CSoundEvent* event = m_events.Events.Get(i);
        if (event->Channel == buffer)
            event->Restart(this);
    }
}
