// Behaviour test for 0x0057A5B6: CTCHeroStats::ResetWhetherToFailQuestOnDeathToDefault() -- the flag at +0x174 becomes true
// Nothing else changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ResetWhetherToFailQuestOnDeathToDefault@CTCHeroStats@@QAEXXZ")
static unsigned char g_stats[0x200];
int main()
{
    char* const level = Here();
    for (int flag = 0; flag < 2; ++flag) { memset(g_stats, 0x5A, sizeof g_stats); g_stats[0x174] = (unsigned char)flag; (Dirty(), Function(g_stats)); for (int i = 0; i < 0x200; ++i) CHECK(g_stats[i] == (i == 0x174 ? 1 : 0x5A)); }
    CHECK(Here() == level);
    printf(g_fails ? "0057a5b6_TEST FAIL\n" : "OK_0057a5b6\n");
    return g_fails ? 1 : 0;
}
