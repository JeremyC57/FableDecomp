// PKCThreadManager::~PKCThreadManager() -- waits for the semaphore at +8 (PKCSemaphore::Wait 0x00C2A090), sleeps 20 ms, closes the thread handle at +4 and clears it; then the semaphore is destroyed (0x00C29FB0)
// Leaf: ??1PKCThreadManager@@QAE@XZ
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C29FB0 ??1PKCSemaphore@@QAE@XZ (was ??1CMember_00c354a0@@QAE@XZ); 0x00C2A090 ?Wait@PKCSemaphore@@QAEXXZ (was ?Clear@CMember_00c354a0@@QAEXXZ); 0x00C354A0 ??1CInputObject_00c48290@@QAE@XZ (was ??1CScriptModule_00c354a0@@QAE@XZ)
// The class is PKCThreadManager: CASyncDecoder keeps the object at +0x38 that the constructor 0x00C355E0 builds, whose trace names .\PKCThreadManager.cpp, and destroys it here. Descriptive (no PDB or RTTI).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C354A0, oracle length 105 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; push edi ; mov [esp+8],esi ; lea edi,[esi+8] ; mov ecx,edi ; mov dword ptr [esp+14h],0 ; call PKCSemaphore::Wait ; push 14h ; call [__imp__Sleep@4] ; mov eax,[esi+4] ; push eax ; call [__imp__CloseHandle@4] ; mov ecx,edi ; mov dword ptr [esi+4],0 ; mov dword ptr [esp+14h],-1 ; call ~PKCSemaphore ; mov ecx,[esp+0Ch] ; pop edi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// The member's address is kept in edi for both its calls; the imports are `__stdcall`. EH state 0
// covers the body (the member is alive). The class stores no vtable. The manifest label is propagated.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds); // IAT 0x0143FE1C = KERNEL32.dll!Sleep
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);          // IAT 0x0143FE30 = KERNEL32.dll!CloseHandle

#include "libpk/PKCSemaphore.h"

struct PKCThreadManager {                  // 12 bytes, the object of the constructor 0x00C355E0
    void* m_pOwner;                        // +0
    void* m_hThread;                       // +4
    PKCSemaphore m_event;                  // +8
    ~PKCThreadManager();
};

PKCThreadManager::~PKCThreadManager()
{
    m_event.Wait();
    Sleep(0x14);
    CloseHandle(m_hThread);
    m_hThread = 0;
}
