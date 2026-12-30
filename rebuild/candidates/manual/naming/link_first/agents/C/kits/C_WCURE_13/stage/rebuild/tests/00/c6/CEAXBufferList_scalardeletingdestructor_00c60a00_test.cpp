// Links the row's object: the scalar deleting destructor of CEAXBufferList. The destructor (bound here) runs on the object, then the library's operator delete (CodaFree, defined here) frees it when bit 0 of the flags is set; the object comes back.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8]; static int g_logs = 0; static void* g_self = 0;
static void Log(char c) { if (g_logs < 7) g_log[g_logs++] = c; }
extern "C" void __fastcall Destroy(void* self, int) { CHECK(self == g_self); Log('~'); }
extern "C" void __cdecl CodaFree(void* p) { CHECK(p == g_self); Log('D'); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCEAXBufferList@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CEAXBufferList@@UAE@XZ=@Destroy@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCCodaObjectBase@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_CodaFree=_Never")
int main()
{
    static const unsigned int flags[8] = { 0, 1, 2, 3, 4, 5, 0x100, 0x101 }; static const unsigned char fills[3] = { 0, 0x5A, 0xFF }; int i, f;
    for (f = 0; f < 3; ++f) for (i = 0; i < 8; ++i) {
        unsigned char mem[12 + 16], want[12 + 16]; std::memset(mem, fills[f], sizeof(mem)); std::memcpy(want, mem, sizeof(mem)); std::memset(g_log, 0, sizeof(g_log)); g_logs = 0; g_self = mem + 8;
        CHECK(Row(g_self, 0, flags[i]) == g_self && std::strcmp(g_log, flags[i] & 1 ? "~D" : "~") == 0 && std::memcmp(mem, want, sizeof(mem)) == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00c60a00_TEST PASS\n");
    return 0;
}
