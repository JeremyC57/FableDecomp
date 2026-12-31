// Links the row's object: NScript::Cjoss_test_scriptsData::Alloc(). Four bytes from operator new, the non-copyable base made there (bound here), then the class's vtable; no memory gives 0.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static unsigned long g_mem[4]; static bool g_full = false; static size_t g_size = 0; static int g_news = 0, g_bases = 0;
void* __cdecl operator new(size_t size) { ++g_news; g_size = size; return g_full ? 0 : &g_mem[1]; }
extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; CHECK(self == &g_mem[1]); *(unsigned long*)self = 0x33333333; return self; }
extern "C" void* __cdecl Row();
#pragma comment(linker, "/alternatename:_Row=?Alloc@Cjoss_test_scriptsData@NScript@@SIPAVCScriptDataBase@@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7Cjoss_test_scriptsData@NScript@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?Init@Cjoss_test_scriptsData@NScript@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnPersist@Cjoss_test_scriptsData@NScript@@UAEXAAVCPersistContext@@@Z=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Never")
int main()
{
    int i; for (i = 0; i < 4; ++i) g_mem[i] = 0x5A5A5A5A;
    CHECK(Row() == &g_mem[1] && g_news == 1 && g_size == 4 && g_bases == 1); CHECK(g_mem[0] == 0x5A5A5A5A && g_mem[1] == (unsigned long)OwnTable && g_mem[2] == 0x5A5A5A5A);
    g_full = true; CHECK(Row() == 0 && g_news == 2 && g_size == 4 && g_bases == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00cd4b20_TEST PASS\n");
    return 0;
}
