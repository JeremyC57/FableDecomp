// Behaviour test for 0x0040E1E0: CPersistContext::GetDefaultVal<CCharString>() -- an empty string: made, copied into the result, destroyed
// The order of the three calls and the two objects.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* result);
#pragma comment(linker, "/alternatename:@Function@4=??$GetDefaultVal@VCCharString@@@CPersistContext@@KI?AVCCharString@@XZ")
static long g_result[2]; static void* g_local;
extern "C" void* __fastcall Construct(void* self) { CHECK(self != g_result); g_local = self; *(long*)self = 0x1234; Log("construct"); return self; }
extern "C" void* __fastcall Copy(void* self, void*, const void* other) { CHECK(self == g_result && other == g_local && *(const long*)other == 0x1234); *(long*)self = 0x1234; Log("copy"); return self; }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_local); Log("destroy"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@Construct@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy@4")
int main()
{
    char* const level = Here();
    g_result[1] = 7; for (int i = 0; i < 3; ++i) { g_result[0] = 0; CHECK((Dirty(), Function(g_result)) == g_result); EXPECT("construct copy destroy "); CHECK(g_result[0] == 0x1234 && g_result[1] == 7); }
    CHECK(Here() == level);
    printf(g_fails ? "0040e1e0_TEST FAIL\n" : "0040e1e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
