// Behaviour test for 0x00557840: NUISystem::CKeyRedefiner::ResetButtonCounts() -- both counters become 0
// The words beside them stay.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function();
#pragma comment(linker, "/alternatename:@Function@0=?ResetButtonCounts@CKeyRedefiner@NUISystem@@SIXXZ")
extern "C" { long g_context[3] = { 5, 6, 7 }; long g_quick[3] = { 8, 9, 10 }; }
#pragma comment(linker, "/alternatename:?ContextButtonCount@CKeyRedefiner@NUISystem@@0JA=_g_context")
#pragma comment(linker, "/alternatename:?QuickAccessButtonCount@CKeyRedefiner@NUISystem@@0JA=_g_quick")
int main()
{
    char* const level = Here();
    (Dirty(), Function()); CHECK(g_context[0] == 0 && g_context[1] == 6 && g_quick[0] == 0 && g_quick[1] == 9 && g_context[2] == 7 && g_quick[2] == 10);
    CHECK(Here() == level);
    printf(g_fails ? "00557840_TEST FAIL\n" : "OK_0x00557840\n");
    return g_fails ? 1 : 0;
}
