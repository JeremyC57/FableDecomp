// Behaviour test for 0x0049DBD0: CWorld::PopDontPopulateNextLoadedRegion() -- gives the flag at +0xD8 and takes it back
// A second question gets false.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?PopDontPopulateNextLoadedRegion@CWorld@@QAE_NXZ")
static unsigned char g_world[0x100];
int main()
{
    char* const level = Here();
    for (int flag = 0; flag < 2; ++flag) { memset(g_world, 0x5A, sizeof g_world); g_world[0xD8] = (unsigned char)flag; CHECK((Dirty(), Function(g_world)) == (flag != 0)); CHECK(!(Dirty(), Function(g_world))); for (int i = 0; i < 0x100; ++i) CHECK(g_world[i] == (i == 0xD8 ? 0 : 0x5A)); }
    CHECK(Here() == level);
    printf(g_fails ? "0049dbd0_TEST FAIL\n" : "0049dbd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
