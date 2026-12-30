// Behaviour test for 0x0056DAB0: std::pair<const long, vector<NUISystem::CMenuEntry*> >::pair(const pair<long, vector<NUISystem::CMenuEntry*> >&) -- the number and a copy of the vector
// Vectors of 0 to 5 pointers; the new block is its own.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" long* __fastcall Function(long* self, void*, const long* other);
#pragma comment(linker, "/alternatename:@Function@12=??$?0JV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@QAE@ABU?$pair@JV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@1@@Z")
int main()
{
    char* const level = Here();
    long values[5] = { 11, 12, 13, 14, 15 }; for (int n = 0; n < 6; ++n) { long other[4] = { -7, (long)values, (long)(values + n), (long)(values + 5) }, self[5]; memset(self, 0x5A, sizeof self); Dirty();
        CHECK((Dirty(), Function(self, 0, other)) == self && self[0] == -7 && self[4] == 0x5A5A5A5A && self[2] - self[1] == n * 4 && self[3] == self[2] && self[1] != (long)values); for (int i = 0; i < n; ++i) CHECK(((long*)self[1])[i] == values[i]); CHECK(other[0] == -7 && other[1] == (long)values); }
    CHECK(Here() == level);
    printf(g_fails ? "0056dab0_TEST FAIL\n" : "0056dab0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
