// Behaviour test for 0x0046BD11: std::uninitialized_fill_n(CMusicSetEntry*, unsigned int, const CMusicSetEntry&) -- n copies of the value, the end is returned
// 0 to 5 copies of 12 bytes; a null start writes nothing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" long* __fastcall Function(long* first, unsigned int n, const long* value);
#pragma comment(linker, "/alternatename:@Function@12=??$uninitialized_fill_n@PAVCMusicSetEntry@@IV1@@std@@YIPAVCMusicSetEntry@@PAV1@IABV1@@Z")
int main()
{
    char* const level = Here();
    long block[18], value[3]; int i; for (i = 0; i < 3; ++i) value[i] = 100 + i;
    for (int n = 0; n < 6; ++n) { memset(block, 0x5A, sizeof block); CHECK((Dirty(), Function(block, n, value)) == block + n * 3); for (i = 0; i < 6 * 3; ++i) CHECK(block[i] == (i < n * 3 ? 100 + i % 3 : 0x5A5A5A5A)); }
    CHECK((Dirty(), Function(0, 0, value)) == 0); CHECK((Dirty(), Function(0, 1, value)) == (long*)12);
    CHECK(Here() == level);
    printf(g_fails ? "0046bd11_TEST FAIL\n" : "FILLN12_OK\n");
    return g_fails ? 1 : 0;
}
