// PKCThreadProc(void* parameter) -- the procedure of a libpk thread: runs the worker of the thread manager in the parameter, then releases the manager's semaphore; a null manager is reported first
// Leaf: ?PKCThreadProc@@YGKPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35510, 197 bytes, `ret 4`, EH frame (the text of the report).
// Retail bytes:  ... mov esi,[esp+18h] ; test esi,esi ; jne go ; (log line as in 0x00C62E60 with line 6) ; go: lea ecx,[esp+18h] ; call CDebugBreak::CDebugBreak ; mov ecx,[esi] ; mov edx,[ecx] ; call [edx] ; lea ecx,[esi+8] ; call PKCSemaphore::Release ; ... xor eax,eax ; ... ret 4
// Name: descriptive (libpk is in no PDB name set and has no RTTI). The constructor 0x00C355E0 hands this address to CreateThread; the report names .\PKCThreadManager.cpp, line 6.
//   Twin: 0x00C62E60.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
struct CThreadOwner_00c35510 {
    virtual void Run();                    // slot 0
};

#include "libpk/PKCSemaphore.h"

struct PKCThreadManager {
    CThreadOwner_00c35510* m_pOwner;       // +0
    long m_4;
    PKCSemaphore m_semaphore;       // +8
};

unsigned long __stdcall PKCThreadProc(void* parameter)
{
    PKCThreadManager* manager = static_cast<PKCThreadManager*>(parameter);
    if (!manager) {
        {
            CString line;
            line << ".\\PKCThreadManager.cpp" << "(" << 6L << ") : " << "Null thread manager" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    manager->m_pOwner->Run();
    manager->m_semaphore.Release();
    return 0;
}
