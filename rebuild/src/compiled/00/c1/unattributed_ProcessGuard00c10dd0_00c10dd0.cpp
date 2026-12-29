// Leaf: ?SetRolloffCurve@CSoundEventManager@@UAEHM@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C10DD0 is slot 11 (+44) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `int SetRolloffCurve(float)` at vftable offset 44; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CEditControlCentre_00c10dd0::ProcessGuard(void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, a `__stdcall` helper takes the argument (@ 0x00C1BD80), bits 1 and 2 of the flags at +0x7c8 are set, and the optional object at +0x64 of the object at +4 is poked through virtual slot 0; returns 0
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10DD0, oracle length 119 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[arg] ; push eax ; mov dword ptr [esp+18h],0 ; call Helper ; or dword ptr [esi+7C8h],6 ; mov esi,[esi+4] ; mov eax,[esi+64h] ; test eax,eax ; je skip ; mov ecx,eax ; mov edx,[ecx] ; call [edx] ; skip: lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; xor eax,eax ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 4
// The helper takes its argument on the stack and cleans it (no `add esp` after the call), so it
// is `__stdcall`. The manifest label is propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "fable_compiler.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14


void __stdcall Helper_00c1bd80(void* argument);   // 0x00C1BD80

struct CListener_00c10dd0 {
    virtual void Poke();                   // slot 0
};

struct COwner_00c10dd0 {
    unsigned char _pad[0x64];
    CListener_00c10dd0* m_pListener;       // +0x64
    FABLE_FORCEINLINE void PokeListener() { if (m_pListener) m_pListener->Poke(); }
};

int CSoundEventManager::SetRolloffCurve(float curve)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Helper_00c1bd80(*reinterpret_cast<void**>(&curve));   // the landed callee view takes the same stack word
    Member7c8 |= 6;
    reinterpret_cast<COwner_00c10dd0*>(Owner)->PokeListener();
    return 0;
}
