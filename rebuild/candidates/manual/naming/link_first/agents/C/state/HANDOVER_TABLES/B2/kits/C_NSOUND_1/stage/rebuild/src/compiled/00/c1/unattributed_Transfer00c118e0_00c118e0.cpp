// Leaf: ?SetReverbLevel@CSoundEventManager@@UAEXMM@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C118E0 is slot 36 (+144) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void SetReverbLevel(float, float)` at vftable offset 144; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CPersistContext_00c118e0::Transfer(void*, void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the fader at +0x7d8 takes both words as SetValue(value, time) (@ 0x00C25FF0)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C118E0, oracle length 105 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[b] ; mov ecx,[a] ; push eax ; push ecx ; lea ecx,[esi+7D8h] ; mov dword ptr [esp+1Ch],0 ; call CTarget::Transfer ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 8
// The scoped-lock shape with two forwarded arguments on an embedded member. The manifest label
// is propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
// NFB7 (2026-12-08, run libpk): the +0x7D8 member is libpk/CFader.h's CFader (the sound-event manager's fader, CSoundEventManager.h) and the
//   callee is the landed CFader::SetValue(float value, float time) 0x00C25FF0 (?SetValue@CFader@@QAEXMM@Z; was the local
//   ?Transfer@CTarget_00c118e0@@QAEXPAX0@Z). This function is slot 36 of the manager's table 0x012B2748 (0x012B27D8): its own name and its
//   void* words (the floats, passed by their bits) stay until that table's slot signature is ruled (RULINGS_NEEDED R-NFB7-2).
#define FABLE_RETAIL_CFADER_SETVALUE_DECL
#include "libpk/CFader.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14


struct CPersistContext_00c118e0 {
    unsigned char _pad[0x7d8];
    CFader        m_fader;                 // +0x7d8
};

void CSoundEventManager::SetReverbLevel(float a, float b)
{
    CPersistContext_00c118e0* self = reinterpret_cast<CPersistContext_00c118e0*>(this);   // the landed layout view of this row
    PKCProtectionInstance lock(&g_soundSystemLock);
    self->m_fader.SetValue(a, b);
}
