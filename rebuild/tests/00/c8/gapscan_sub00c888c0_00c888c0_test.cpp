// Behaviour test for 0x00C888C0: CNullAudioStream::Read(buffer, frames) -- always fails: -1
// The answer on a filled object, which stays as it was; the stack and the registers after the call.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" long __fastcall Function(void* self, void* edx, void* buffer, unsigned long frames);
#pragma comment(linker, "/alternatename:@Function@16=?Read@CNullAudioStream@@UAEJPAUSAudioBuffer@@K@Z")
static long g_answer;
// three values that the compiler holds in registers over the call: a function that does not give back the registers or the stack spoils them
extern "C" { long g_held[3] = { 0x1234567, 0x2345678, 0x3456789 }; }
#pragma optimize("gty", on)
static __declspec(noinline) bool Kept(void* self) { long x = g_held[0], y = g_held[1], z = g_held[2]; g_answer = (FillStack(), Function)(self, 0, self, 100); return x == g_held[0] && y == g_held[1] && z == g_held[2]; }
#pragma optimize("", on)
int main()
{
    long self[3] = { 0x5A5A5A5A, 0x5A5A5A5A, 0x5A5A5A5A }; CHECK(Kept(self) && g_answer == -1); CHECK(self[0] == 0x5A5A5A5A && self[1] == 0x5A5A5A5A && self[2] == 0x5A5A5A5A);
    printf(g_fails ? "00c888c0_TEST FAIL\n" : "PASS_00c888c0\n");
    return g_fails ? 1 : 0;
}
