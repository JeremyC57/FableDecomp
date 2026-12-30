// Behaviour test for 0x004AE9D0: CNetworkClient::Update(long, unsigned long, unsigned long) -- a local game (+0x2662) keeps the frame and the two checksums
// A game over the network keeps nothing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, long frame, unsigned long checksum1, unsigned long checksum2);
#pragma comment(linker, "/alternatename:@Function@20=?Update@CNetworkClient@@QAEXJKK@Z")
static unsigned char g_client[0x2680];
int main()
{
    char* const level = Here();
    for (int local = 0; local < 2; ++local) { memset(g_client, 0x5A, sizeof g_client); g_client[0x2662] = (unsigned char)local; (Dirty(), Function(g_client, 0, 0x11111111, 0x22222222, 0x33333333));
        for (int i = 0; i < 0x2680; ++i) CHECK(g_client[i] == (i == 0x2662 ? local : !local || i < 0x266C || i >= 0x2678 ? 0x5A : i < 0x2670 ? 0x11 : i < 0x2674 ? 0x22 : 0x33)); }
    CHECK(Here() == level);
    printf(g_fails ? "004ae9d0_TEST FAIL\n" : "OK_0x004ae9d0\n");
    return g_fails ? 1 : 0;
}
