// Behaviour test for 0x00C547D0: CSalXTC::Process(pLeft, pRight)
// Three frames of noise against a second model of the filter: both buffers, both histories, the filter words and the index.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* self, void*, int* left, int* right);
#pragma comment(linker, "/alternatename:@Function@16=?Process@CSalXTC@@QAEXPAH0@Z")
static int Noise() { static unsigned int s = 12345; s = s * 1103515245 + 12345; return (int)(s >> 12) % 40000 - 20000; }
int main()
{
    static int state[36], left[130], right[130], history[2][10], y[2]; state[35] = 0x5A5A5A5A; int at = 0;
    for (int frame = 0; frame < 3; ++frame) {
        int want[2][128], i; for (i = 0; i < 130; ++i) { left[i] = Noise(); right[i] = Noise(); } for (i = 0; i < 128; ++i) { want[0][i] = left[i]; want[1][i] = right[i]; } int l = left[128], r = right[128];
        for (i = 0; i < 128; ++i) { int s; for (s = 0; s < 2; ++s) y[s] += (y[s] * -335 - history[s][at] * 258) >> 12; for (s = 0; s < 2; ++s) { want[s][i] += y[1 - s]; history[s][at] = want[s][i]; } at = (at + 1) % 10; }
        Function(state, 0, left, right); for (i = 0; i < 128; ++i) CHECK(left[i] == want[0][i] && right[i] == want[1][i]); CHECK(left[128] == l && right[128] == r);
        for (i = 0; i < 10; ++i) CHECK(state[i] == history[0][i] && state[16 + i] == history[1][i]); for (i = 10; i < 16; ++i) CHECK(!state[i] && !state[16 + i]); CHECK(state[32] == y[0] && state[33] == y[1] && state[34] == at && state[35] == 0x5A5A5A5A);
    }
    printf(g_fails ? "00c547d0_TEST FAIL\n" : "00c547d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
