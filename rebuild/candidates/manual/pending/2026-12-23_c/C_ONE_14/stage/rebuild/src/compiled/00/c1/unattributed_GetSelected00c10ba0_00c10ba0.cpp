// Leaf: ?GetSampleRate@CSoundEventManager@@UAEHXZ
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C10BA0 is slot 4 (+16) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `int GetSampleRate()` at vftable offset 16; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CEditControlCentre_00c10ba0::GetSelected() -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the object at +0x7bc is queried out of line (@ 0x00C1C030) and the result returned
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10BA0, oracle length 97 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+7BCh] ; mov dword ptr [esp+14h],0 ; call CTarget::Get ; lea ecx,[esp+4] ; mov esi,eax ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret
// The scoped-lock shape of `2026-10-14_linux_i1117` with a returned result kept in esi across the
// lock's destructor. The manifest label is propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CAUDIORESOURCES_GETSAMPLERATE_DECL
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

int CSoundEventManager::GetSampleRate()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return reinterpret_cast<CAudioResources*>(Resources)->GetSampleRate();
}
