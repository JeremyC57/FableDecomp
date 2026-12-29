// Behaviour test for 0x009A6B90 CCountedPointer<CDebugManager>::DeleteData(void*): the delete-expression of the counted object, linked with the row object.
#include <cstdio>
#include <cstdlib>
class CDebugManager;
template <class T> class CCountedPointer { public: static void __fastcall DeleteData(void* data); };   // the row
static int g_n = 0; static void* g_p = 0;
void __cdecl operator delete(void* p) { ++g_n; g_p = p; }

int main()
{
    static int block[16]; int i; for (i = 0; i < 16; ++i) block[i] = i;
    g_n = 0; CCountedPointer<CDebugManager>::DeleteData(block);
    bool ok = g_n == 1 && g_p == block;
    for (i = 0; i < 16; ++i) ok &= block[i] == i;                             // no destructor runs
    std::printf(ok ? "009a6b90_TEST PASS\n" : "009a6b90_TEST FAIL\n");
    return ok ? 0 : 1;
}
