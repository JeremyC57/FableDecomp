// Behaviour test for 0x004E8BFF: std::uninitialized_fill_n(CDefIndex*, unsigned int, const CDefIndex&) -- n copies of the value, the end is returned
// 0 to 5 copies of 4 bytes; a null start writes nothing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" long* __fastcall Function(long* first, unsigned int n, const long* value);
#pragma comment(linker, "/alternatename:@Function@12=??$uninitialized_fill_n@PAVCDefIndex@@IV1@@std@@YIPAVCDefIndex@@PAV1@IABV1@@Z")
int main()
{
    char* const level = Here();
    long block[6], value[1]; int i; for (i = 0; i < 1; ++i) value[i] = 100 + i;
    for (int n = 0; n < 6; ++n) { memset(block, 0x5A, sizeof block); CHECK((Dirty(), Function(block, n, value)) == block + n * 1); for (i = 0; i < 6 * 1; ++i) CHECK(block[i] == (i < n * 1 ? 100 + i % 1 : 0x5A5A5A5A)); }
    CHECK((Dirty(), Function(0, 0, value)) == 0); CHECK((Dirty(), Function(0, 1, value)) == (long*)4);
    CHECK(Here() == level);
    printf(g_fails ? "004e8bff_TEST FAIL\n" : "FILLN_OK\n");
    return g_fails ? 1 : 0;
}
