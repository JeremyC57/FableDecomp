// CSoundEventManager::GetWaitingEventCount() -- EH-framed: under the module lock (critical section @ 0x0143BB14), counts the events of the pool at +0x5c (count at +0x60, element accessor @ 0x00C13620) that are active (@ 0x00C20840) and waiting (@ 0x00C20EF0, state 2..4); the counter lives in the frame
// Leaf: ?GetWaitingEventCount@CSoundEventManager@@UAEIXZ
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C125E0, oracle length 148 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,0Ch ; push ebx ; push esi ; mov ebx,ecx ; push offset g_section ; lea ecx,[esp+10h] ; call CScopedLock::CScopedLock ; mov eax,[ebx+60h] ; xor esi,esi ; cmp eax,esi ; mov [esp+1Ch],esi ; mov [esp+8],esi ; jbe done ; push ebp ; push edi ; lea ebp,[ebx+5Ch] ; loop: push esi ; mov ecx,ebp ; call CSoundEventPool::Get ; mov edi,eax ; mov ecx,edi ; call CSoundEvent::IsActive ; test eax,eax ; je next ; mov ecx,edi ; call CSoundEvent::IsWaiting ; test eax,eax ; je next ; inc dword ptr [esp+10h] ; next: mov eax,[ebx+60h] ; inc esi ; cmp esi,eax ; jb loop ; pop edi ; pop ebp ; done: lea ecx,[esp+0Ch] ; mov dword ptr [esp+1Ch],-1 ; call ~CScopedLock ; mov ecx,[esp+14h] ; mov eax,[esp+8] ; ...
// Identity (sweep1, 2026-10-25): vtable 0x012B2748 slot 30 (0x012B27C0, its only reference) of the libpk sound-event
//   manager, between QueryBinding (slot 29, 0x00C11C00) and CountPlayingEvents (slot 31, 0x00C12680, the same walk
//   with IsPlayingPhysical/IsPlayingVirtual). The callees are the CSoundEvent state tests: IsActive @ 0x00C20840 (state
//   word +0xAC != 0) and the landed CSoundEvent::IsWaiting @ 0x00C20EF0 (state 2, 3 or 4: the describer 0x00C21040's
//   "Waiting for ..." states). Naming: libpk class set CSoundEventManager (vtable 0x012B2748) / CSoundEvent (0xB4 bytes);
//   descriptive method name (no PDB covers libpk).
// Label correction: the old row named the class CInventory_00c125e0 and the method CountSelectedBindings (callees
//   "IsBound"/"IsSelected") while its `// Leaf:` named the manifest's propagated "GetTexturesInUse", which matched no
//   symbol (the grade fell back to the largest function); the catalog's "CVtable_012b2748::vfunc_30" is the slot.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?CountWaitingEvents@CSoundEventManager@@QAEKXZ. It is slot 30 of the table 0x012B2748, and the slot has this name in the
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

unsigned int CSoundEventManager::GetWaitingEventCount()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    unsigned int count = 0;
    for (unsigned long i = 0; i < m_events.Events.m_count; ++i) {
        CSoundEvent* event = m_events.Events.Get(i);
        if (event->IsActive() && event->IsWaiting())
            ++count;
    }
    return count;
}
