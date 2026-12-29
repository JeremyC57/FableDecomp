// Leaf: ?EventStop@CSoundEventManager@@UAEXI@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11330 is slot 22 (+88) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void EventStop(unsigned)` at vftable offset 88; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CInventory_00c11330::ProcessSelection(void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the observable member at +0x2c looks the key up (@ 0x00C21E20); when found the observer is told through virtual slot 1 with `this` and the inventory refreshes itself out of line (@ 0x00C10CD0)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11330, oracle length 116 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[key] ; push eax ; lea ecx,[esi+2Ch] ; mov dword ptr [esp+18h],0 ; call CObservable::Find ; test eax,eax ; je done ; mov edx,[eax] ; push esi ; mov ecx,eax ; call [edx+4] ; mov ecx,esi ; call Refresh ; done: lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 4
// The slot-1 sibling of the slot-4 notification at 0x00C114B0 with a refresh after the call.
// The manifest label is propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14


struct CInventory_00c11330;
struct CObserver_00c11330 {
    virtual void v00();
    virtual void Select(CInventory_00c11330* source);   // slot 1
};

struct CObservable_00c11330 {
    long m_a;
    CObserver_00c11330* Find(void* key);   // 0x00C21E20
};

struct CInventory_00c11330 {
    unsigned char _pad[0x2c];
    CObservable_00c11330 m_observable;     // +0x2c
    void Refresh();                        // 0x00C10CD0
};

void CSoundEventManager::EventStop(unsigned int handle)
{
    CInventory_00c11330* self = reinterpret_cast<CInventory_00c11330*>(this);   // the landed layout view of this row
    PKCProtectionInstance lock(&g_soundSystemLock);
    CObserver_00c11330* observer = self->m_observable.Find((void*)handle);
    if (observer) {
        observer->Select(self);
        self->Refresh();
    }
}
