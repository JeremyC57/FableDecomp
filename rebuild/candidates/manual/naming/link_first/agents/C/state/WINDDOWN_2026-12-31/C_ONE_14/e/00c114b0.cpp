// Leaf: ?EventRelease@CSoundEventManager@@UAEXI@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C114B0 is slot 23 (+92) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void EventRelease(unsigned)` at vftable offset 92; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CInventory_00c114b0::NotifyObserver(void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the observable member at +0x2c looks the key up (@ 0x00C21E20) and the observer found is told through virtual slot 4 with `this`
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C114B0, oracle length 109 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[key] ; push eax ; lea ecx,[esi+2Ch] ; mov dword ptr [esp+18h],0 ; call CObservable::Find ; test eax,eax ; je done ; mov edx,[eax] ; push esi ; mov ecx,eax ; call [edx+10h] ; done: lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 4
// The one-argument form of the observer notification of `2026-10-14_linux_i1116`. The manifest
// label is propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventSet.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::EventRelease(unsigned int handle)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CSoundEvent* event = reinterpret_cast<CSoundEventSet*>(EventSetStorage)->FindInChildThenSelf(handle);   // the shared class gives the set as bytes in this branch
    if (event)
        event->EventRelease(this);
}
