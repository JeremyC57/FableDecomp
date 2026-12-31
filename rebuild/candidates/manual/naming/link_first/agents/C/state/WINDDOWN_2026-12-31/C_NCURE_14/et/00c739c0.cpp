// Links the row's object: the scalar deleting destructor of CRegistryKey. An open key is closed and forgotten, a closed one left alone; then operator delete when bit 0 of the flags is set.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned long g_mem[8]; static int g_closed = 0, g_freed = 0;
extern "C" long __stdcall Close(void* key) { ++g_closed; CHECK(key == (void*)0x1234 && g_mem[3] == 0x1234 && g_freed == 0); return 5; }
extern "C" void* g_import; void* g_import = (void*)Close;                             // the entry of ADVAPI32.dll
void __cdecl operator delete(void* p) { ++g_freed; CHECK(p == g_mem + 2 && g_mem[3] == 0); }
extern "C" void* const OwnTable[];                                                     // in the row's object
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCRegistryKey@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CRegistryKey@@6B@")
#pragma comment(linker, "/alternatename:__imp__RegCloseKey@4=_g_import")
int main()
{
    int f, open, i; static const unsigned int flags[6] = { 0, 1, 2, 3, 0x100, 0xFFFFFFFF };
    for (f = 0; f < 6; ++f) for (open = 0; open < 2; ++open) {
        for (i = 0; i < 8; ++i) g_mem[i] = 0x5A5A5A5A; g_mem[3] = open ? 0x1234 : 0; g_closed = g_freed = 0;
        CHECK(Row(g_mem + 2, 0, flags[f]) == g_mem + 2); CHECK(g_closed == open && g_freed == (int)(flags[f] & 1));
        for (i = 0; i < 8; ++i) CHECK(g_mem[i] == (i == 2 ? (unsigned long)OwnTable : i == 3 ? 0 : 0x5A5A5A5A));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00c739c0_TEST PASS\n");
    return 0;
}
