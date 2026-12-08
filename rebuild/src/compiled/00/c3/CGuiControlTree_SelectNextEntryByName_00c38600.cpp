// CGuiControlTree::SelectNextEntryByName(void*, void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the tree member at +0xc selects out of line (@ 0x00C0B570) with (name, 0, context)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C38600, oracle length 104 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[context] ; mov ecx,[name] ; push eax ; push 0 ; push ecx ; lea ecx,[esi+0Ch] ; mov dword ptr [esp+20h],0 ; call CTree::Select ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 8
// The scoped-lock shape with three forwarded arguments on an embedded member. The class comes
// from the manifest label; the tree member is descriptive.
// NFB5 (2026-12-08): the 0x00C0B570 callee is the shared libpk/CFader.h CRampedParam::SetTarget(float target, float rate, float time)
//   (FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29; descriptive `?SetTarget@CRampedParam@@QAEXMMM@Z`, the spelling of the landed 0x00C0B880 /
//   0x00C25FF0 and of account B's 0x00C0B570 draft; libpk has no PDB). Was a local stand-in member CGuiTree_00c38600 with Select(void*, void*, void*) (`?Select@CGuiTree_00c38600@@QAEXPAX00@Z`).
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CFader.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


class CGuiControlTree { public:
    unsigned char _pad[0xc];
    CRampedParam m_param;                  // +0xc the ramped parameter 0x00C0B570 retargets
    void SelectNextEntryByName(void* name, void* context);
};

void CGuiControlTree::SelectNextEntryByName(void* name, void* context)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_param.SetTarget(*reinterpret_cast<float*>(&name), 0.0f, *reinterpret_cast<float*>(&context));   // the self keeps its void* words
}