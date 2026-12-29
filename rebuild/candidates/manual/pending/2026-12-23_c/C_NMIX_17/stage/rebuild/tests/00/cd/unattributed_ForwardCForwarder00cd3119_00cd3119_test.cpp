// Behaviour test for 0x00CD3119: std::__copy_backward_ptrs over CScriptGameResourceObjectScriptedThingBase -- assigns the things of a range one by one
// Ranges of 0 to 3 things of 16 bytes: the order of the assignments and the answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

extern "C" void* __fastcall Function(void* first, void* last, void* result, const void* tag);
#pragma comment(linker, "/alternatename:@Function@16=??$__copy_backward_ptrs@PAVCScriptGameResourceObjectScriptedThingBase@@PAV1@@std@@YIPAVCScriptGameResourceObjectScriptedThingBase@@PAV1@00ABU__false_type@0@@Z")
static char g_from[4][16], g_to[4][16];
extern "C" void* __fastcall Assign(char* self, void*, const char* other) { LogF("%d=%d", (self - g_to[0]) / 16, (other - g_from[0]) / 16); CHECK((self - g_to[0]) % 16 == 0 && (other - g_from[0]) % 16 == 0); return self; }
#pragma comment(linker, "/alternatename:??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z=@Assign@12")
int main()
{
    static const char* const want[] = { "", "3=0 ", "3=1 2=0 ", "3=2 2=1 1=0 " };
    for (int n = 0; n < 4; ++n) { CHECK((FillStack(), Function)(g_from[0], g_from[n], g_to[0] + 64, 0) == g_to[0] + 64 - 16 * n); EXPECT(want[n]); }
    printf(g_fails ? "00cd3119_TEST FAIL\n" : "00cd3119_TEST PASS\n");
    return g_fails ? 1 : 0;
}
