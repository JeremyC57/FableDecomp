// Leaf: ?EventGetPosition@CSoundEventManager@@UAEMIAAH@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11650 is slot 28 (+112) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `float EventGetPosition(unsigned, int&)` at vftable offset 112; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CInventory_00c11650::GetItemValue(void*, float*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, when the observable member at +0x2c does not know the key (@ 0x00C21E20) the out word is zeroed and the default value @ 0x0122DED8 (1.0f) returned, else the observer's virtual slot 9 (with `this` and the out pointer) yields the float, parked in the dead out-pointer slot across the lock's destructor
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11650, oracle length 165 bytes. Built under /EHsc.
// Retail bytes:  ... call CObservable::Find ; test eax,eax ; mov ecx,[out] ; jne hit ; mov [ecx],eax ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; fld dword ptr [pool] ; pop esi ; ... ret 8 ; hit: mov edx,[eax] ; push ecx ; push esi ; mov ecx,eax ; call [edx+24h] ; fstp dword ptr [out] ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; fld dword ptr [out] ; ...
// The manifest label is propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14


struct CInventory_00c11650;
struct CObserver_00c11650 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual float GetValue(CInventory_00c11650* source, float* out);   // slot 9
};

struct CObservable_00c11650 {
    long m_a;
    CObserver_00c11650* Find(void* key);   // 0x00C21E20
};

// the pool @ 0x0122DED8 holds 1.0f

struct CInventory_00c11650 {
    unsigned char _pad[0x2c];
    CObservable_00c11650 m_observable;     // +0x2c
};

float CSoundEventManager::EventGetPosition(unsigned int handle, int& loops)
{
    CInventory_00c11650* self = reinterpret_cast<CInventory_00c11650*>(this);   // the landed layout view of this row
    PKCProtectionInstance lock(&g_soundSystemLock);
    CObserver_00c11650* observer = self->m_observable.Find((void*)handle);
    if (!observer) {
        loops = 0;
        return 1.0f;
    }
    return observer->GetValue(self, reinterpret_cast<float*>(&loops));   // event slot 9
}
