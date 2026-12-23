// Leaf: ?GetValue@CReactionFrequency_00c1e500@@QAEMXZ
// Flags: /O2 /Oy /W3 /EHsc
// CReactionFrequency_00c1e500::GetValue() -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the float query @ 0x00C2D9A0 on the member at +8 of the object at +4, the result parked in the frame across the lock's destructor
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1E500, oracle length 101 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,0Ch ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+0Ch] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+4] ; add ecx,8 ; mov dword ptr [esp+18h],0 ; call CTarget::Get ; fstp dword ptr [esp+4] ; lea ecx,[esp+8] ; mov dword ptr [esp+18h],-1 ; call ~PKCProtectionInstance ; fld dword ptr [esp+4] ; mov ecx,[esp+10h] ; pop esi ; mov fs:[0],ecx ; add esp,18h ; ret
// The scoped-lock shape of `2026-10-14_linux_i1117` returning a float: the result is stored to a
// frame temporary before the lock's destructor and reloaded after it. The manifest label is
// propagated garbage; the class is named by address.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#include "libpk/CAudioFormat.h"

struct CTargetOwner_00c1e500 {
    unsigned char _pad[8];
    CAudioFormat m_format;                 // +8
};

struct CReactionFrequency_00c1e500 {
    unsigned char _pad[4];
    CTargetOwner_00c1e500* m_pOwner;       // +4
    float GetValue();
};

float CReactionFrequency_00c1e500::GetValue()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return m_pOwner->m_format.GetApproxDurationInSecs()             /* 0x00C2D9A0 */;
}