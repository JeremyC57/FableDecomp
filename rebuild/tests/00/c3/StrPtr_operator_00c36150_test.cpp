// Behaviour test for 0x00C36150 CSemaphore::Wait: a real Win32 semaphore. A free count is taken (0), an empty one times out (1).
#include <cstdio>
#pragma comment(lib, "kernel32.lib")
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount, const char* name);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);
#include "libpk/CSemaphore.h"                                    // Wait comes from the source object; the constructor 0x00C36120 is another row
int main()
{
    void* storage = 0;
    CSemaphore& s = *reinterpret_cast<CSemaphore*>(&storage);
    s.m_handle = CreateSemaphoreA(0, 1, 1, 0);
    if (s.m_handle == 0) { std::printf("00c36150_TEST FAIL create\n"); return 1; }
    if (s.Wait(0) != 0) { std::printf("00c36150_TEST FAIL free count\n"); return 1; }
    if (s.Wait(0) != 1) { std::printf("00c36150_TEST FAIL empty count\n"); return 1; }
    ReleaseSemaphore(s.m_handle, 1, 0);
    if (s.Wait(0xffffffff) != 0) { std::printf("00c36150_TEST FAIL released\n"); return 1; }
    void* none = 0;
    CSemaphore& bad = *reinterpret_cast<CSemaphore*>(&none);                                // WAIT_FAILED is not a timeout
    if (bad.Wait(0) != 0) { std::printf("00c36150_TEST FAIL bad handle\n"); return 1; }
    std::printf("00c36150_TEST PASS\n");
    return 0;
}
