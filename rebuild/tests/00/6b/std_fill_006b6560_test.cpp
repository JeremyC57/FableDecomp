// Behaviour test for 0x006B6560 std::fill over CIDrawEnvironmentParams::CThemeChannel: links the row's object. Each channel of the range is assigned once, in order, with the class's own operator= (0x006B6180); the value and the channels behind the range stay.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??4CThemeChannel@CIDrawEnvironmentParams@@QAEAAU01@ABU01@@Z=@Set@12")
#pragma comment(linker, "/alternatename:@Row@12=??$fill@PAUCThemeChannel@CIDrawEnvironmentParams@@U12@@std@@YIXPAUCThemeChannel@CIDrawEnvironmentParams@@0ABU12@@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_raw[5 * 0x1F0], g_value[0x1F0]; static int g_sets;
extern "C" void* __fastcall Set(char* self, int, const char* other) { WANT(self == g_raw + 0x1F0 + 0x1F0 * g_sets && other == g_value); ++g_sets; return self; }
extern "C" void __fastcall Row(char* first, char* last, const char* value);
int main()
{
    memset(g_raw, 0x33, sizeof g_raw); for (int n = 0; n < 4; ++n) { g_sets = 0; Row(g_raw + 0x1F0, g_raw + 0x1F0 * (n + 1), g_value); WANT(g_sets == n); } for (int i = 0; i < sizeof g_raw; ++i) if (g_raw[i] != 0x33) { WANT(!"a byte was written"); break; }
    printf(g_bad ? "006b6560_TEST FAIL\n" : "006b6560_TEST PASS\n");
    return g_bad ? 1 : 0;
}
