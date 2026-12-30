// CSoundEventManager::SetRolloffCurve(float curve) -- under the library's lock, sets the roll-off of the library, marks gain and roll-off as changed and lets the atmosphere system, when there is one, update its maps; returns 0
// Leaf: ?SetRolloffCurve@CSoundEventManager@@UAEHM@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C10DD0 is slot 11 (+44) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `int SetRolloffCurve(float)` at vftable offset 44; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI).
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10DD0, 119 bytes, EH frame (the lock).
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[arg] ; push eax ; mov dword ptr [esp+18h],0 ; call ::SetRolloffCurve ; or dword ptr [esi+7C8h],6 ; mov esi,[esi+4] ; mov eax,[esi+64h] ; test eax,eax ; je skip ; mov ecx,eax ; mov edx,[ecx] ; call [edx] ; skip: lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; xor eax,eax ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 4
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundSystemOwner.h"
#include "engine/LHA_CAtmosSystem.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void __stdcall SetRolloffCurve(float curve);        // 0x00C1BD80

int CSoundEventManager::SetRolloffCurve(float curve)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    ::SetRolloffCurve(curve);
    Member7c8 |= 6;                                 // the gain and the roll-off have changed
    if (Owner->Atmos)
        Owner->Atmos->UpdateMaps();
    return 0;
}
