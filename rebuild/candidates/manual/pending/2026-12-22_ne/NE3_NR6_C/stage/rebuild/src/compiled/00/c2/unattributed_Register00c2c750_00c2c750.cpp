// Leaf: ?Register@CParticleProgram_00c2c750@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// CParticleProgram_00c2c750::Register() -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the object at +4 registers `this` out of line (@ 0x00C14A50)
// Name: 0x00C14A50 is PKCDeferredBank::DeleteAtmos(LHA::CAtmos*): it deletes its argument through slot 7, ~CAtmos in the LHA::CAtmos type record.
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2C750, oracle length 91 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+4] ; push esi ; mov dword ptr [esp+18h],0 ; call CTarget::Add ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret
// The scoped-lock shape of `2026-10-14_linux_i1117` with the body a call on the member pointer at
// +4 taking `this`. The manifest label is propagated; the class is named by address.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


// NF188 (2026-11-20, q4960): the callee 0x00C14A50 is the landed PKCDeferredBank::DeleteAtmos (descriptive libpk name, owner decision
//   2026-11-01; its self row and the bank destructor 0x00C14F90 bind ?DeleteAtmos@PKCDeferredBank@@QAEXPAVCAtmos@LHA@@@Z). The member
//   at +4 is that bank (was the stand-in CTarget_00c2c750::Add); this object is the bank's data object, passed as LHA::CAtmos
//   (no shared header for either class: the 0x00C14A50 row's shape, declaration only).
namespace LHA { class CAtmos; }
class PKCDeferredBank {
public:
    void DeleteAtmos(LHA::CAtmos* data);           // 0x00C14A50
};

struct CParticleProgram_00c2c750 {
    unsigned char _pad[4];
    PKCDeferredBank* m_pTarget;                 // +4
    void Register();
};

void CParticleProgram_00c2c750::Register()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_pTarget->DeleteAtmos(reinterpret_cast<LHA::CAtmos*>(this));
}