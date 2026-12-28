// Behaviour test for 0x00B2AD90: CEngineSurfaceCompositionManager::ProcessLoading(use time limit, end time) -- the queues of the two banks
// The flag and the time go on as they came, each bank or list once, in this order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Function(void* object, void* edx, bool useTimeLimit, double endTime);
#pragma comment(linker, "/alternatename:@Function@20=?ProcessLoading@CEngineSurfaceCompositionManager@@QAEX_NN@Z")
static char g_object[0xC00]; static bool g_flag; static double g_end;
extern "C" void __fastcall Process(void* part, void*, bool useTimeLimit, double endTime) { sprintf(g_log + strlen(g_log), "+%x ", (unsigned)((char*)part - g_object)); CHECK(useTimeLimit == g_flag && endTime == g_end); }
#pragma comment(linker, "/alternatename:?ProcessLoadingQueue@CResourceBank@@QAEX_NN@Z=@Process@20")
int main()
{
    static const double times[] = { 0.0, -1.5, 1234567.890625, 1e300 };
    for (int k = 0; k < 8; ++k) { g_flag = (k & 1) != 0; g_end = times[k / 2]; memset(g_object, 0x5A, sizeof g_object); Function(g_object, 0, g_flag, g_end); EXPECT("+4fc +808 "); for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(g_object[i] == 0x5A); }
    printf(g_fails ? "00b2ad90_TEST FAIL\n" : "00b2ad90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
