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
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14


struct CInventory_00c114b0;
struct CObserver_00c114b0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Notify(CInventory_00c114b0* source);   // slot 4
};

struct CObservable_00c114b0 {
    long m_a;
    CObserver_00c114b0* Find(void* key);   // 0x00C21E20
};

struct CInventory_00c114b0 {
    unsigned char _pad[0x2c];
    CObservable_00c114b0 m_observable;     // +0x2c
};

void CSoundEventManager::EventRelease(unsigned int handle)
{
    CInventory_00c114b0* self = reinterpret_cast<CInventory_00c114b0*>(this);   // the landed layout view of this row
    PKCProtectionInstance lock(&g_soundSystemLock);
    CObserver_00c114b0* observer = self->m_observable.Find((void*)handle);
    if (observer)
        observer->Notify(self);
}
