// Behaviour test for 0x004379F0: CPlayerGui::HideScreenshotMessage() -- the counter (+0x2C) of the drawer of the NPC names (+0x248) becomes -1
// Nothing else changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?HideScreenshotMessage@CPlayerGui@@QAEXXZ")
static unsigned char g_gui[0x260]; static long g_drawer[0x20];
int main()
{
    char* const level = Here();
    int i; memset(g_gui, 0x5A, sizeof g_gui); memset(g_drawer, 0x5A, sizeof g_drawer); At<void*>(g_gui, 0x248) = g_drawer; (Dirty(), Function(g_gui));
    for (i = 0; i < 0x20; ++i) CHECK(g_drawer[i] == (i == 11 ? -1 : 0x5A5A5A5A)); for (i = 0; i < 0x260; ++i) CHECK((i >= 0x248 && i < 0x24C) || g_gui[i] == 0x5A); CHECK(At<void*>(g_gui, 0x248) == g_drawer);
    CHECK(Here() == level);
    printf(g_fails ? "004379f0_TEST FAIL\n" : "PASS_004379f0\n");
    return g_fails ? 1 : 0;
}
