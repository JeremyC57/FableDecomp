// Leaf: ?SetReverbFadeDownTimeMS@CSoundEventManager@@UAEXM@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C117F0 is slot 34 (+136) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void SetReverbFadeDownTimeMS(float)` at vftable offset 136; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CParticleProgram_00c117f0::AddConstraintRepeat(void*) -- under a scoped lock over the global @ 0x0143BB14 (ctor @ 0x00C0FFC0, dtor @ 0x00C0FFE0), the observable member at +0x7d8 adds the observer (@ 0x00C25E50); EH-framed
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C117F0, oracle length 100 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[observer] ; push eax ; lea ecx,[esi+0x7d8] ; mov dword ptr [esp+18h],0 ; call AddObserver ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 4
// Observer registration under the global observer lock: an 8-byte scoped lock is built over the
// global lock object @ 0x0143BB14 (EH state 0 while it lives), the observable member at
// +0x7d8 adds the observer out of line (@ 0x00C25E50), and the lock is destroyed (state -1).
// Built under /EHsc (the `__ehhandler` is not compared; the funclet lands through the funclet
// pass). The manifest label is propagated; the class is named by address. One of 3
// bodies of this shape.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;   // 0x0143BB14


struct CObservable {
    long m_a;
    void AddObserver_00c25e50(void* observer);      // 0x00C25E50
};

struct CParticleProgram_00c117f0 {
    unsigned char _pad[0x7d8];
    CObservable m_observable;              // +0x7d8
};

void CSoundEventManager::SetReverbFadeDownTimeMS(float timeMS)
{
    CParticleProgram_00c117f0* self = reinterpret_cast<CParticleProgram_00c117f0*>(this);   // the landed layout view of this row
    PKCProtectionInstance lock(&g_lock_0143bb14);
    self->m_observable.AddObserver_00c25e50(*reinterpret_cast<void**>(&timeMS));   // the fader at +0x7D8; the landed callee view takes the same stack word
}
