// Behaviour test of 0x009D4A40, CDefStringTable::SetTableFilename(const CWideString&), run on the row's own object.
// Expected from the code of Fable.exe: CWideString::operator= 0x0099B7D0 is called once, for the string at +0x30 of the table, with the given string. Nothing else is written.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static char g_table[0x38], g_name[4]; static int g_calls, g_fails; static jmp_buf g_before, g_after;
extern "C" const void* __fastcall Assign(void* self, int, const void* from) { ++g_calls; if (self != g_table + 0x30 || from != g_name) { ++g_fails; printf("operator=: +%ld\n", (long)((char*)self - g_table)); } return self; }
extern "C" void __fastcall Function(void* self, int, const void* name);
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:@Function@12=?SetTableFilename@CDefStringTable@@QAEXABVCWideString@@@Z")
int main()
{
    for (int run = 0; run < 3; ++run) {
        char was[sizeof g_table]; memset(g_table, 0x11 * run, sizeof g_table); memcpy(was, g_table, sizeof was); g_calls = 0;
        setjmp(g_before); Function(g_table, 0, g_name); setjmp(g_after);
        if (g_calls != 1 || memcmp(was, g_table, sizeof was) || memcmp(g_before, g_after, 20)) { ++g_fails; printf("run %d: %d calls\n", run, g_calls); }
    }
    printf(g_fails ? "009d4a40_TEST FAIL\n" : "009d4a40_TEST PASS\n"); return g_fails ? 1 : 0;
}
