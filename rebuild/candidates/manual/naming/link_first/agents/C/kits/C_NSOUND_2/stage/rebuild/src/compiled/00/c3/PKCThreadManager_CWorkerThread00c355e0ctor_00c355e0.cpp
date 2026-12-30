// PKCThreadManager::PKCThreadManager(target, params) -- EH-framed constructor (the manifest's "PKCThreadManager::InitializeThread" is propagated; the landed 0x00C48640 allocates it): the target at +0, the handle at +4 cleared, a (0, 1) event part at +8 (@ 0x00C29FC0; destructor @ 0x00C29FB0, state 0); the optional parameter record supplies the stack size and priority; the thread is created on the landed procedure 0x00C35510 with the worker as its argument and a null handle raises the "Problems starting thread" warning (PKCThreadManager.cpp line 23; the string and the trace temporary live in the dead parameter slot, state 1); a non-zero priority is applied (SetThreadPriority)
// Leaf: ??0PKCThreadManager@@QAE@PAXPBUPKCThreadParams@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): the member built out of line @ 0x00C29FC0 is the landed PKCSemaphore (PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount), file .\PKCSemaphore.cpp; dtor 0x00C29FB0); the stand-in spelling is gone.
// Naming (naming wave 21): the error-macro stream is the libpk CString of the landed own rows 0x00C0BA40 / 0x00C0DEC0 / 0x00C0DF00 and the break the landed CDebugBreak 0x00C16750 (as the landed PKCDefaultFileManager ctor 0x00C1AC40 spells the same macro).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C355E0, oracle length 269 bytes. Built under /EHsc.
// Retail bytes:  ... mov eax,[esp+14h] ; push esi ; push edi ; mov esi,ecx ; push 1 ; push 0 ; lea ecx,[esi+8] ; mov [esp+10h],esi ; mov [esi],eax ; mov dword ptr [esi+4],0 ; call PKCSemaphore::PKCSemaphore ; mov ecx,[esp+20h] ; xor eax,eax ; xor edi,edi ; test ecx,ecx ; mov dword ptr [esp+14h],0 ; je a ; mov eax,[ecx] ; mov edi,[ecx+4] ; a: push 0 ; push 0 ; push esi ; push offset ThreadProc ; push eax ; push 0 ; call [__imp_CreateThread] ; test eax,eax ; mov [esi+4],eax ; jne b ; mov ecx,[g_pchNil] ; mov [esp+1Ch],ecx ; mov edx,offset ".\PKCThreadManager.cpp" ; lea ecx,[esp+1Ch] ; mov byte ptr [esp+14h],1 ; call Append ; ... mov edx,17h ; ... call AppendNumber ; ... call Append ("Problems starting thread") ; ... call Append ("\n") ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+1Ch] ; call eax ; skip: lea ecx,[esp+1Ch] ; mov byte ptr [esp+14h],0 ; call ~CString ; lea ecx,[esp+1Ch] ; call CDebugBreak::CDebugBreak ; b: test edi,edi ; je done ; mov edx,[esi+4] ; push edi ; push edx ; call [__imp_SetThreadPriority] ; done: ... mov eax,esi ; ... ret 8
// Name: the class is the PKCThreadManager of the trace text; its destructor 0x00C354A0 ends the same three members. The name of the parameter record is descriptive (libpk has no PDB or RTTI).
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* attributes, unsigned long stackSize, unsigned long (__stdcall* start)(void*), void* parameter, unsigned long flags, unsigned long* threadId);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, long priority);

#include "libpk/PKCThreadManager.h"

PKCThreadManager::PKCThreadManager(void* target, const PKCThreadParams* params)
    : m_pTarget(static_cast<PKCThreadTarget*>(target)), m_hThread(0), m_done(0, 1)
{
    unsigned long stackSize = 0;
    long priority = 0;
    if (params) {
        stackSize = params->m_stackSize;
        priority = params->m_priority;
    }
    m_hThread = CreateThread(0, stackSize, PKCThreadProc, this, 0, 0);
    if (m_hThread == 0) {
        {
            CString line;
            line << ".\\PKCThreadManager.cpp" << "(" << (long)23 << ") : " << "Problems starting thread" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (priority)
        SetThreadPriority(m_hThread, priority);
}
