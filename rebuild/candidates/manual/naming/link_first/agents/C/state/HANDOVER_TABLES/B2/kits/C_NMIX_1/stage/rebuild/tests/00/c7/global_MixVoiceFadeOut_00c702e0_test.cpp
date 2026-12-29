// Behaviour test for 0x00C702E0: CSalRenderHrtfMMX::HrtfFadeOut(source, filter, front, rear) -- one block through the ramped kernels
// One, two, four and six output channels, both orders of the outputs, delays of 0 and 40 samples; every argument of the kernels.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl CFunction(const short* source, const void* filter, long* front, long* rear);
#pragma comment(linker, "/alternatename:_CFunction=?HrtfFadeOut@CSalRenderHrtfMMX@@CAXPBFPBUFilterHrtfMMX@@PAH2@Z")
extern "C" { char g_sal[0x1D8]; void* g_salPointer = g_sal; }
#pragma comment(linker, "/alternatename:?g_pSal@@3PAVCSalPlatform@@A=_g_salPointer")
static short g_source[400]; static char g_filter[0x124]; static long g_front[1], g_rear[1];
static void SetFilter(int major, bool reverse, bool silent) { memset(g_filter, 0x5A, sizeof g_filter); At<long>(g_filter, 0x110) = 0x1234560; At<long>(g_filter, 0x118) = major; At<long>(g_filter, 0x11C) = 3; At<bool>(g_filter, 0x120) = silent; At<bool>(g_filter, 0x121) = reverse; At<unsigned short>(g_filter, 0x122) = 0xBEEF; }
#define COMMON CHECK(source == g_source + 200 - At<long>(g_filter, 0x118) && coeffs == 0x1234560 && minor == 3 && count == g_count)
static unsigned long g_count = 32;
extern "C" void __cdecl Two(const short* source, unsigned long coeffs, unsigned long minor, unsigned long count, long* first, long* second, unsigned short aux, short start, short step) { COMMON; CHECK(aux == 0xBEEF && start == 0x7FFF && step == -0x100); CHECK(first != second && (first == g_front || first == g_rear) && (second == g_front || second == g_rear)); Log(first == g_front ? "front-rear" : "rear-front"); }
extern "C" void __cdecl One(const short* source, unsigned long coeffs, unsigned long minor, unsigned long count, long* output, short start, short step) { COMMON; CHECK(output == g_front && start == 0x7FFF && step == -0x100); Log("one"); }
#pragma comment(linker, "/alternatename:?ResampleStereoRampMMX@@YAXPBFKKKPAJ1GFF@Z=_Two")
#pragma comment(linker, "/alternatename:?ResampleMonoRampMMX@@YAXPBFKKKPAJFF@Z=_One")
int main()
{
    static const int channels[4] = { 1, 2, 4, 6 };
    for (int k = 0; k < 16; ++k) { At<int>(g_sal, 0x1BC) = channels[k & 3]; bool reverse = (k & 4) != 0; SetFilter(k & 8 ? 40 : 0, reverse, false); CFunction(g_source + 200, g_filter, g_front, g_rear); EXPECT((k & 3) < 2 ? "one " : reverse ? "rear-front " : "front-rear "); }
    printf(g_fails ? "00c702e0_TEST FAIL\n" : "00c702e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
