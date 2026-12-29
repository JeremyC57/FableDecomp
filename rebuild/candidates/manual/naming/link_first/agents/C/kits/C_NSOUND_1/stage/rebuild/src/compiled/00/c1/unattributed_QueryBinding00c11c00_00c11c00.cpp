// Leaf: ?EventGetState@CSoundEventManager@@UAEHI@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11C00 is slot 29 (+116) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `int EventGetState(unsigned)` at vftable offset 116; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CInventory_00c11c00::QueryBinding(void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, when the observable member at +0x2c knows the key (@ 0x00C21E20) and the observer accepts `this` (virtual slot 11, byte result) its value (virtual slot 10 with `this`) is returned, else the observer is reset with `this` (virtual slot 1); -1 when nothing applies
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11C00, oracle length 171 bytes. Built under /EHsc.
// Retail bytes:  ... call CObservable::Find ; mov esi,eax ; test esi,esi ; je miss ; mov edx,[esi] ; push edi ; mov ecx,esi ; call [edx+2Ch] ; test al,al ; mov ecx,esi ; push edi ; jne hit ; mov eax,[esi] ; call [eax+4] ; miss: lea ecx,[esp+8] ; mov dword ptr [esp+18h],-1 ; call ~PKCProtectionInstance ; pop edi ; or eax,-1 ; ... ret 4 ; hit: mov edx,[esi] ; call [edx+28h] ; lea ecx,[esp+8] ; mov esi,eax ; ...
// The `this` push is shared by the two slot calls (hoisted above the branch). The manifest
// label is propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14


struct CInventory_00c11c00;
struct CObserver_00c11c00 {
    virtual void v00();
    virtual void Reset(CInventory_00c11c00* source);     // slot 1
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09();
    virtual long GetValue(CInventory_00c11c00* source);  // slot 10
    virtual bool Accepts(CInventory_00c11c00* source);   // slot 11
};

struct CObservable_00c11c00 {
    long m_a;
    CObserver_00c11c00* Find(void* key);   // 0x00C21E20
};

struct CInventory_00c11c00 {
    unsigned char _pad[0x2c];
    CObservable_00c11c00 m_observable;     // +0x2c
};

int CSoundEventManager::EventGetState(unsigned int handle)
{
    CInventory_00c11c00* self = reinterpret_cast<CInventory_00c11c00*>(this);   // the landed layout view of this row
    PKCProtectionInstance lock(&g_soundSystemLock);
    CObserver_00c11c00* observer = self->m_observable.Find((void*)handle);
    if (observer) {
        if (!observer->Accepts(self)) {
            observer->Reset(self);
            return -1;   // LHA::CEngine::E_STATE_INVALID
        }
        return observer->GetValue(self);
    }
    return -1;
}
