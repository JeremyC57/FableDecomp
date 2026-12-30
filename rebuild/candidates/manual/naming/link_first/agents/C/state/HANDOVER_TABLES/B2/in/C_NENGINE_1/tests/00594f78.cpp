// Behaviour test for 0x00594F78: CVirtualKeyboard::`scalar deleting destructor'
// The keyboard is destroyed first; its memory goes back only when bit 0 of the flags is set; the keyboard comes back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_sink; static void Fill() { unsigned char b[1200]; memset(b, 0x5A, sizeof b); g_sink += b[g_fails & 1023]; }
static void (*g_fill)() = Fill;                                                // the stack below the call is no zero block

extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCVirtualKeyboard@@QAEPAXI@Z")
static char g_keyboard[3][0x10]; static int g_which;
extern "C" void __fastcall Destroy(char* self) { CHECK(self == g_keyboard[g_which]); Log("destroy"); }
void __cdecl operator delete(void* p) { CHECK(p == g_keyboard[g_which]); Log("delete"); }
#pragma comment(linker, "/alternatename:??1CVirtualKeyboard@@QAE@XZ=@Destroy@4")
int main()
{
    static const unsigned int flags[8] = { 0, 1, 2, 3, 4, 5, 0x100, 0xFFFFFFFF };
    for (g_which = 0; g_which < 3; ++g_which)
        for (int i = 0; i < 8; ++i) {
            g_fill(); CHECK(Function(g_keyboard[g_which], (void*)0x1234, flags[i]) == g_keyboard[g_which]);
            EXPECT(flags[i] & 1 ? "destroy delete " : "destroy ");
        }
    printf(g_fails ? "00594f78_TEST FAIL\n" : "AUTO_TINY_00594f78_TEST PASS\n");
    return g_fails ? 1 : 0;
}
