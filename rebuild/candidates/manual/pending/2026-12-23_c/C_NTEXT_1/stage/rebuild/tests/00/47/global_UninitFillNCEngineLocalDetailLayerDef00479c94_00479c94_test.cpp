// Behaviour test for 0x00479C94: std::uninitialized_fill_n(CEngineLocalDetailLayerDef*, unsigned int, const CEngineLocalDetailLayerDef&) -- n copies made by the copy constructor, the end is returned
// 0 to 5 elements of 0x54 bytes; at address 0 none is made.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" unsigned char* __fastcall Function(unsigned char* first, unsigned int n, const void* value);
#pragma comment(linker, "/alternatename:@Function@12=??$uninitialized_fill_n@PAVCEngineLocalDetailLayerDef@@IV1@@std@@YIPAVCEngineLocalDetailLayerDef@@PAV1@IABV1@@Z")
static unsigned char g_block[6 * 0x54]; static long g_value; static int g_next;
extern "C" void* __fastcall Copy(void* self, void*, const void* other) { CHECK(self == g_block + g_next * 0x54 && other == &g_value); ++g_next; return self; }
#pragma comment(linker, "/alternatename:??0CEngineLocalDetailLayerDef@@QAE@ABV0@@Z=@Copy@12")
int main()
{
    char* const level = Here();
    for (int n = 0; n < 6; ++n) { g_next = 0; CHECK((Dirty(), Function(g_block, n, &g_value)) == g_block + n * 0x54 && g_next == n); }
    g_next = 0; CHECK((Dirty(), Function(0, 0, &g_value)) == 0 && (Dirty(), Function(0, 1, &g_value)) == (unsigned char*)0x54 && g_next == 0);
    CHECK(Here() == level);
    printf(g_fails ? "00479c94_TEST FAIL\n" : "00479c94_TEST PASS\n");
    return g_fails ? 1 : 0;
}
