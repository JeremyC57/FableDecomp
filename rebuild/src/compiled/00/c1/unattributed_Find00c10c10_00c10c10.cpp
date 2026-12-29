// Leaf: ?SetCaptureOutputCallback@CSoundEventManager@@UAEHPAVCCaptureOutput@LHA@@@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C10C10 is slot 5 (+20) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `int SetCaptureOutputCallback(LHA::CCaptureOutput*)` at vftable offset 20; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CEditControlCentre_00c10c10::Find(void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the object at +0x7bc is queried out of line (@ 0x00C1BEC0) with the argument; the result survives the lock's destructor in esi
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10C10, oracle length 104 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[key] ; mov ecx,[esi+7BCh] ; push eax ; mov dword ptr [esp+18h],0 ; call CTarget::Find ; lea ecx,[esp+4] ; mov esi,eax ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 4
// The scoped-lock shape with a forwarded argument and a returned result. The manifest label is
// propagated garbage; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14


struct CTarget_00c10c10 {
    void* Find(void* key);                 // 0x00C1BEC0
};

int CSoundEventManager::SetCaptureOutputCallback(LHA::CCaptureOutput* callback)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return (int)reinterpret_cast<CTarget_00c10c10*>(Resources)->Find(callback);
}
