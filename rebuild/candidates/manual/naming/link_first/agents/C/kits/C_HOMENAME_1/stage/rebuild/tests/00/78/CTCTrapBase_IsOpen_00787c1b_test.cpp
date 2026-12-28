// Behaviour test for 0x00787C1B: CTCTrapBase::IsOpen() -- asks the trap opener, the fade in / fade out object at +0x38
// The answer of the opener is the answer of the trap.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" bool __fastcall Function(void* trap);
#pragma comment(linker, "/alternatename:@Function@4=?IsOpen@CTCTrapBase@@QBE_NXZ")
static char g_trap[0x80]; static bool g_open; static int g_calls;
extern "C" bool __fastcall IsOpen(void* opener) { ++g_calls; CHECK(opener == g_trap + 0x38); return g_open; }
#pragma comment(linker, "/alternatename:?IsOpen@CFadeInFadeOutBase@@QBE_NXZ=@IsOpen@4")
int main()
{
    for (int k = 0; k < 4; ++k) { g_open = (k & 1) != 0; g_calls = 0; CHECK(Function(g_trap) == g_open && g_calls == 1); }
    for (int i = 0; i < (int)sizeof g_trap; ++i) CHECK(g_trap[i] == 0);
    printf(g_fails ? "00787c1b_TEST FAIL\n" : "00787c1b_TEST PASS\n");
    return g_fails ? 1 : 0;
}
