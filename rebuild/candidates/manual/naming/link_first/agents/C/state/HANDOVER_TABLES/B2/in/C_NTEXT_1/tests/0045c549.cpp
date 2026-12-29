// Behaviour test for 0x0045C549: CSoundThemeDef::Copy(const CDefClassBase*) -- the assignment of the class
// Object and argument go on as they are.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, const void* other);
#pragma comment(linker, "/alternatename:@Function@12=?Copy@CSoundThemeDef@@UAEXPBVCDefClassBase@@@Z")
static long g_def, g_other;
extern "C" void* __fastcall Assign(void* self, void*, const void* other) { CHECK(self == &g_def && other == &g_other); Log("assign"); return self; }
#pragma comment(linker, "/alternatename:??4CSoundThemeDef@@QAEAAV0@ABV0@@Z=@Assign@12")
int main()
{
    char* const level = Here();
    (Dirty(), Function(&g_def, 0, &g_other)); EXPECT("assign ");
    for (int i = 0; i < 1000000; ++i) { Function(&g_def, 0, &g_other); g_log[0] = 0; }
    CHECK(Here() == level);
    printf(g_fails ? "0045c549_TEST FAIL\n" : "OK_0045c549_THUNK\n");
    return g_fails ? 1 : 0;
}
