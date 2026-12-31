// Leaf: ?SetListenerSpatialData@CSoundEventManager@@UAEXABVCVector@LHA@@00@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C10FE0 is slot 12 (+48) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void SetListenerSpatialData(const LHA::CVector&, const LHA::CVector&, const LHA::CVector&)` at vftable offset 48; the retail `ret N` agrees.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10FE0, oracle length 178 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,2Ch ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[a] ; fld dword ptr [eax+8] ; mov dword ptr [esp+38h],0 ; fld dword ptr [eax+4] ; mov eax,[eax] ; fstp dword ptr [esp+28h] ; mov [esp+24h],eax ; mov eax,[b] ; mov ecx,[eax] ; fstp dword ptr [esp+2Ch] ; fld dword ptr [eax+8] ; mov [esp+18h],ecx ; fld dword ptr [eax+4] ; mov eax,[c] ; mov edx,[eax] ; fstp dword ptr [esp+1Ch] ; lea ecx,[esp+18h] ; fstp dword ptr [esp+20h] ; mov [esp+0Ch],edx ; fld dword ptr [eax+8] ; lea edx,[esp+24h] ; fld dword ptr [eax+4] ; lea eax,[esp+0Ch] ; push eax ; fstp dword ptr [esp+14h] ; push ecx ; push edx ; fstp dword ptr [esp+20h] ; mov ecx,esi ; call Update ; ...
// The callee is the overload that takes C3DVector, 0x00C10E50.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_SETLISTENERPOS_ONE
#include "engine/C3DVector.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::SetListenerSpatialData(const LHA::CVector& position, const LHA::CVector& front, const LHA::CVector& top)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    C3DVector first(position.X, position.Y, position.Z);
    C3DVector second(front.X, front.Y, front.Z);
    C3DVector third(top.X, top.Y, top.Z);
    SetListenerSpatialData(first, second, third);
}
