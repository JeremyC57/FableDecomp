// Leaf: ?SetListenerPos@CSoundEventManager@@UAEXABVCVector@LHA@@@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C110A0 is slot 13 (+52) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void SetListenerPos(const LHA::CVector&)` at vftable offset 52; the retail `ret N` agrees.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C110A0, oracle length 120 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,14h ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[arg] ; fld dword ptr [eax+8] ; lea ecx,[esp+0Ch] ; fld dword ptr [eax+4] ; mov eax,[eax] ; fstp dword ptr [esp+10h] ; push ecx ; mov ecx,esi ; fstp dword ptr [esp+18h] ; mov dword ptr [esp+24h],0 ; mov [esp+10h],eax ; call Update ; lea ecx,[esp+4] ; mov dword ptr [esp+20h],-1 ; call ~PKCProtectionInstance ; ...
// The copy is a three-float constructor (`C3DVector(x, y, z)`) evaluated from the argument's
// The callee is the overload that takes C3DVector, 0x00C10F40.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_SETLISTENERPOS_ONE
#include "engine/C3DVector.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::SetListenerPos(const LHA::CVector& position)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    C3DVector local(position.X, position.Y, position.Z);
    SetListenerPos(local);
}
