// Leaf: ??0CASyncDecoder@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// CASyncDecoder::CASyncDecoder() -- EH-framed default constructor (the manifest's "CScriptDefinitionManager_Initialize" is propagated): the worker at +0x00 is built first (@ 0x00C485E0; destructor @ 0x00C48220, state 0), the thread pointer at +0x38 cleared, an 8-byte thread parameter record {0x3000, 0} built on the frame and a 12-byte worker thread allocated from the decoder and the record (null-checked `new`, state 1 frees it if the constructor @ 0x00C355E0 throws); a null thread raises the "EMEM" warning (CASyncDecoder.cpp line 193; state 2 covers the string, the CDebugBreak temporary lands on a free frame byte)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48640, oracle length 254 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,14h ; push ebx ; push esi ; mov esi,ecx ; mov [esp+10h],esi ; call CASyncDecoderWorker::CASyncDecoderWorker ; xor ebx,ebx ; push 0Ch ; mov [esp+28h],ebx ; mov [esi+38h],ebx ; mov [esp+1Ch],ebx ; mov dword ptr [esp+18h],3000h ; call operator new ; add esp,4 ; mov [esp+0Ch],eax ; cmp eax,ebx ; mov byte ptr [esp+24h],1 ; je null ; lea ecx,[esp+14h] ; push ecx ; push esi ; mov ecx,eax ; call CWorkerThread_00c355e0::CWorkerThread_00c355e0 ; jmp got ; null: xor eax,eax ; got: cmp eax,ebx ; mov byte ptr [esp+24h],bl ; mov [esi+38h],eax ; jne done ; mov edx,[_afxPchNil] ; mov [esp+0Ch],edx ; mov edx,offset ".\CASyncDecoder.cpp" ; lea ecx,[esp+0Ch] ; mov byte ptr [esp+24h],2 ; call operator<< ; ... mov edx,0C1h ; ... call operator<<(long) ; ... call operator<< ("EMEM") ; ... call operator<< ("\n") ; mov eax,[g_pfnAssertHook] ; cmp eax,ebx ; je skip ; mov ecx,[esp+0Ch] ; call eax ; skip: lea ecx,[esp+0Ch] ; mov byte ptr [esp+24h],bl ; call ~CString ; lea ecx,[esp+0Bh] ; call CDebugBreak::CDebugBreak ; done: ... mov eax,esi ; ... ret
// The worker is a member: no class table of CASyncDecoder is stored after its constructor. The thread keeps the class of its landed constructor 0x00C355E0.
void* __cdecl operator new(unsigned int size);
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

struct SThreadParams_00c355e0 {            // 8 bytes: stack size and priority (the 0x00C355E0 row's record)
    long m_stackSize;
    long m_flags;
};

struct CWorkerThread_00c355e0 {            // 12 bytes (the 0x00C355E0 row's spelling, as CTimerHost 0x00C25B10)
    unsigned char _body[0xc];
    CWorkerThread_00c355e0(void* owner, const SThreadParams_00c355e0* params);   // 0x00C355E0
};

#include "libpk/CASyncDecoder.h"

CASyncDecoder::CASyncDecoder()
    : m_worker(), m_pThread(0)
{
    SThreadParams_00c355e0 params;
    params.m_flags = 0;                    // retail stores the flags before the stack size
    params.m_stackSize = 0x3000;
    m_pThread = new CWorkerThread_00c355e0(this, &params);
    if (m_pThread == 0) {
        {
            CString line;
            line << ".\\CASyncDecoder.cpp" << "(" << 193L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
}
