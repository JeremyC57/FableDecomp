// Behaviour test for 0x0048BC40: CThing::IsIncludedInThingScans() const -- in the scans (4) and activated (8), not dead (1), not in limbo (0x20)
// Every value of the byte at +0x91, with the bytes round it full and empty.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsIncludedInThingScans@CThing@@QBE_NXZ")
static unsigned char g_thing[0xA0];
int main()
{
    char* const level = Here();
    for (int round = 0; round < 2; ++round) for (int state = 0; state < 256; ++state) { memset(g_thing, round ? 0xFF : 0, sizeof g_thing); g_thing[0x91] = (unsigned char)state; CHECK((Dirty(), Function(g_thing)) == ((state & 0x2D) == 0x0C)); }
    CHECK(Here() == level);
    printf(g_fails ? "0048bc40_TEST FAIL\n" : "OK_0x0048bc40\n");
    return g_fails ? 1 : 0;
}
