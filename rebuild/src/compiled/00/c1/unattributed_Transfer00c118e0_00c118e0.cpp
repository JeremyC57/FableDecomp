// CPersistContext_00c118e0::Transfer(void*, void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the fader at +0x7d8 takes both words as SetValue(value, time) (@ 0x00C25FF0)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C118E0, oracle length 105 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[b] ; mov ecx,[a] ; push eax ; push ecx ; lea ecx,[esi+7D8h] ; mov dword ptr [esp+1Ch],0 ; call CTarget::Transfer ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 8
// The scoped-lock shape with two forwarded arguments on an embedded member. The manifest label
// is propagated; the class is named by address.
#include "libpk/PKCProtectionInstance.h"
// NFB7 (2026-12-08, run libpk): the +0x7D8 member is libpk/CFader.h's CFader (the sound-event manager's fader, CSoundEventManager.h) and the
//   callee is the landed CFader::SetValue(float value, float time) 0x00C25FF0 (?SetValue@CFader@@QAEXMM@Z; was the local
//   ?Transfer@CTarget_00c118e0@@QAEXPAX0@Z). This function is slot 36 of the manager's table 0x012B2748 (0x012B27D8): its own name and its
//   void* words (the floats, passed by their bits) stay until that table's slot signature is ruled (RULINGS_NEEDED R-NFB7-2).
#define FABLE_RETAIL_CFADER_SETVALUE_DECL
#include "libpk/CFader.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


struct CPersistContext_00c118e0 {
    unsigned char _pad[0x7d8];
    CFader        m_fader;                 // +0x7d8
    void Transfer(void* a, void* b);
};

void CPersistContext_00c118e0::Transfer(void* a, void* b)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_fader.SetValue(*reinterpret_cast<float*>(&a), *reinterpret_cast<float*>(&b));
}