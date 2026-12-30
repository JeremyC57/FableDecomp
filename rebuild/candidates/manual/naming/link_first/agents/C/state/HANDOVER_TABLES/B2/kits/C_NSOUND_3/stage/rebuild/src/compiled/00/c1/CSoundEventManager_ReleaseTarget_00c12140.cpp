// CSoundEventManager::ReleaseBank(CStreamSoundBank* bank) -- a bank goes away: under the module lock (0x0143BB14) every active event that plays a sample of the bank is stopped, the cached buffer of each of the bank's samples is released and deleted, the loading buffers let their samples of the bank go, and every pooled resource of the bank is deactivated and forgets it
// Leaf: ?ReleaseBank@CSoundEventManager@@QAEXPAVCStreamSoundBank@@@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C12140, oracle length 291 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,8 ; push ebx ; push ebp ; push esi ; push edi ; mov ebp,ecx ; push offset g_section ; lea ecx,[esp+14h] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[ebp+60h] ; mov edi,[esp+28h] ; xor ebx,ebx ; cmp eax,ebx ; mov [esp+20h],ebx ; jbe keys ; acts: push ebx ; lea ecx,[ebp+5Ch] ; call PKCFrallocStatic<CSoundEvent>::Get ; mov esi,eax ; mov ecx,esi ; call CSoundEvent::IsActive ; test eax,eax ; je nexta ; mov eax,[esi+18h] ; test eax,eax ; je nexta ; cmp [eax+4],edi ; jne nexta ; push ebp ; mov ecx,esi ; call CSoundEvent::Stop ; nexta: mov eax,[ebp+60h] ; inc ebx ; cmp ebx,eax ; jb acts ; keys: mov eax,[edi+34h] ; xor ebx,ebx ; test eax,eax ; jbe drop ; jmp keyloop ; keyloop: mov eax,[edi+2Ch] ; mov ecx,[eax+ebx*4] ; mov edx,[ebp+284h] ; mov [esp+28h],ecx ; lea ecx,[ebp+284h] ; lea eax,[esp+28h] ; push eax ; call [edx+44h] ; mov esi,eax ; test esi,esi ; je nextk ; push ebp ; mov ecx,esi ; call CStreamBuffer::Release ; mov ecx,esi ; call CStreamBuffer::~CStreamBuffer ; push esi ; call operator delete ; add esp,4 ; nextk: mov eax,[edi+34h] ; inc ebx ; cmp ebx,eax ; jb keyloop ; drop: lea ebx,[ebp+2Ch] ; push edi ; mov ecx,ebx ; call CSoundEventSet::ReleaseBankBuffers ; push edi ; mov ecx,ebx ; call CSoundEventSet::FindWithBank ; mov esi,eax ; test esi,esi ; je done ; events: push ebp ; mov ecx,esi ; call CItem::Reset ; push edi ; mov ecx,ebx ; mov dword ptr [esi+20h],0 ; call CSoundEventSet::FindWithBank ; mov esi,eax ; test esi,esi ; jne events ; done: lea ecx,[esp+10h] ; mov dword ptr [esp+20h],-1 ; call ~PKCProtectionInstance ; ... ret 4
// Identity: `this` is the CSoundEventManager (vtable 0x012B2748): the +0x5C pool of 0xB4-byte CSoundEvents (IsActive 0x00C20840, Stop 0x00C21620, as in Shutdown
//   0x00C123B0) and the +0x2C event set. The argument is the bank: it is compared with the bank pointer (+0x20) of each CPooledResource and with the bank (+4) of each
//   event's sample, and its caller 0x00C08940 deletes it afterwards through slot 6, the destructor of LHA::CBank. libpk has no PDB or RTTI; the names are descriptive
//   (was the stand-in ReleaseTarget; the manifest label "CTCHero_SaveDataToOutputStream" is propagated).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_CHECK_EXISTING_PASS23
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_CSOUNDEVENTSET_FINDWITHFIELD
#define FABLE_RETAIL_CSOUNDEVENTSET_BANK_VISITORS
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_KEYFIELDS
#define FABLE_RETAIL_CSOUNDEVENT_ISACTIVE
#define FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
struct CPhysicalPlayer;
struct CSoundEvent;                               // class key as in the home row of 0x00C13620
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CPooledResource.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
#include "libpk/CStreamSoundBank.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::ReleaseBank(CStreamSoundBank* bank)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    for (unsigned long i = 0; i < m_events.Events.m_count; ++i) {
        CSoundEvent* event = m_events.Events.Get(i);
        if (event->IsActive() && event->Field18 && ((CSample*)event->Field18)->m_pHost == (CStreamSoundBank*)bank)
            event->Stop(this);
    }
    for (unsigned long k = 0; k < bank->m_samples.m_count; ++k) {
        CSample* sample = bank->m_samples.m_data[k];
        CStreamBuffer* buffer = m_events.CachedBuffers.FindBySample(&sample);
        if (buffer) {
            buffer->Release(this);
            delete buffer;
        }
    }
    m_events.ReleaseBankBuffers(bank);
    CPooledResource* resource;
    while ((resource = m_events.FindWithBank(bank)) != 0) {
        resource->Deactivate(this);
        resource->m_pBank = 0;
    }
}
