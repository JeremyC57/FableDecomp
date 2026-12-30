// Behaviour test for 0x00B288C0: CEngineComponentParams::CEngineComponentParams() -- the interpolation information at +4 is made, the rest stays
// The object is returned.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CEngineComponentParams@@QAE@XZ")
static long g_params[0x22];
extern "C" void* __fastcall Construct(void* self) { CHECK(self == g_params + 1); Log("info"); return self; }
#pragma comment(linker, "/alternatename:??0CEngineInterpolationInfo@@QAE@XZ=@Construct@4")
int main()
{
    char* const level = Here();
    memset(g_params, 0x5A, sizeof g_params); CHECK((Dirty(), Function(g_params)) == g_params); EXPECT("info "); for (int i = 0; i < 0x22; ++i) CHECK(g_params[i] == 0x5A5A5A5A);
    CHECK(Here() == level);
    printf(g_fails ? "00b288c0_TEST FAIL\n" : "00b288c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
