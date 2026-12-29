// Behaviour test for 0x00C0B900 CString::FreeData(CStringData*): gives the block back, linked with the row object.
#include <cstdio>
#include <cstdlib>
struct CStringData;
class CString { public: static void __fastcall FreeData(CStringData* data); };   // the row
static int g_n = 0; static void* g_p = 0; void __cdecl operator delete(void* p) { ++g_n; g_p = p; }

int main()
{
    int block[4] = { 1, 2, 3, 4 }; CString::FreeData((CStringData*)block);
    bool ok = g_n == 1 && g_p == block && block[0] == 1 && block[3] == 4;
    std::printf(ok ? "PASS_00c0b900\n" : "00c0b900_TEST FAIL\n");
    return ok ? 0 : 1;
}
