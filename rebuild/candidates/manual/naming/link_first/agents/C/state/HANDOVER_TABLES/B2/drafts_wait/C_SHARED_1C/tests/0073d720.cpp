// Behaviour test for 0x0073D720: std::__unguarded_insertion_sort_aux over pairs of 8 bytes with an unsigned key
// It links the row's own object. Expected from the code of Fable.exe: each element of the range moves down past the greater keys before it; equal keys keep their order; nothing outside is touched. An element that is not greater stands before the range.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define SAME() do { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, g_want); } g_log[0] = g_want[0] = 0; } while (0)
enum { SIZE = 8 }; static char g_room[100 * SIZE]; static char* const g_first = g_room + 8 * SIZE;                       // the range starts at element 0; places are numbers of elements
static int At(char* p) { CHECK((p - g_first) % SIZE == 0); return (int)(p - g_first) / SIZE; }
extern "C" void __fastcall Function(char* first, char* last, void* type, int compare);
#pragma comment(linker, "/alternatename:@Function@16=??$__unguarded_insertion_sort_aux@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@U12@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@00V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z")
int main()
{
    unsigned int seed = 7; unsigned int a[40][2], b[40][2];
    for (int start = 1; start < 6; ++start) for (int n = 0; n < 30; ++n) for (int range = 2; range < 200; range *= 3) {
        for (int i = 0; i < 40; ++i) { seed = seed * 1103515245 + 12345; a[i][0] = i ? (seed >> 16) % range * 0x1000000u : 0; a[i][1] = i; }                     // keys past 0x7FFFFFFF too
        memcpy(b, a, sizeof b); for (int k = start; k < start + n; ++k) for (int j = k; b[j][0] < b[j - 1][0]; --j) { unsigned int t[2]; memcpy(t, b[j], 8); memcpy(b[j], b[j - 1], 8); memcpy(b[j - 1], t, 8); }
        Function((char*)a[start], (char*)a[start + n], 0, 0x1234); CHECK(!memcmp(a, b, sizeof a));
    }
    printf(g_fails ? "0073d720_TEST FAIL\n" : "0073d720_TEST PASS\n");
    return g_fails ? 1 : 0;
}
