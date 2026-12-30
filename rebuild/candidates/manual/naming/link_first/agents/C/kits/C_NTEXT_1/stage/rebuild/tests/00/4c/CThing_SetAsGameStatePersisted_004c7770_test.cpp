// Behaviour test for 0x004C7770: CThing::SetAsActivated(bool) -- bit 3 of the state byte +0x91
// The other bits and bytes stay, for every start value.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, bool activated);
#pragma comment(linker, "/alternatename:@Function@12=?SetAsActivated@CThing@@QAEX_N@Z")
static unsigned char g_thing[0xA0];
int main()
{
    char* const level = Here();
    for (int state = 0; state < 256; ++state) for (int on = 0; on < 2; ++on) { memset(g_thing, 0x5A, sizeof g_thing); g_thing[0x91] = (unsigned char)state; (Dirty(), Function(g_thing, 0, on != 0)); for (int i = 0; i < 0xA0; ++i) CHECK(g_thing[i] == (i == 0x91 ? (state & ~8) | on * 8 : 0x5A)); }
    CHECK(Here() == level);
    printf(g_fails ? "004c7770_TEST FAIL\n" : "OK_0x004c7770\n");
    return g_fails ? 1 : 0;
}
