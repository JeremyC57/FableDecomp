// Behaviour test for 0x009054F0: NBalverineCombat::SetLungedThisFrame()
// The frame of the world is remembered, each time anew.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static long g_frame; extern "C" long __fastcall GetFrame() { return g_frame; }
extern "C" { long g_last = 5; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?LungeLastFrameUsed@NBalverineCombat@@3JA=_g_last")
extern "C" void __fastcall Function();
#pragma comment(linker, "/alternatename:@Function@0=?SetLungedThisFrame@NBalverineCombat@@YIXXZ")
int main()
{
    CHECK(g_last == 5); g_frame = 1234; Function(); CHECK(g_last == 1234); g_frame = 77; Function(); CHECK(g_last == 77);
    printf(g_fails ? "009054f0_TEST FAIL\n" : "009054f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
