// Behaviour test for 0x009BE2D0: CDisplayManager::CalculateD3DPresentationInterval(description) -- the Direct3D value of an interval
// At once, or every 1, 2, 3 or 4 blanks; any other count is at once too.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" unsigned long __fastcall Function(void* manager, void* edx, const void* description);
#pragma comment(linker, "/alternatename:@Function@12=?CalculateD3DPresentationInterval@CDisplayManager@@AAEIABVCPresentationIntervalDesc@1@@Z")
int main()
{
    static const unsigned long expected[] = { 1, 1, 2, 4, 8 }; struct { bool AtOnce; long Count; } description;
    for (long count = -2; count < 9; ++count) for (int k = 0; k < 2; ++k) { description.AtOnce = k != 0; description.Count = count; CHECK(Function(0, 0, &description) == (k || count < 0 || count > 4 ? 0x80000000 : expected[count])); }
    printf(g_fails ? "009be2d0_TEST FAIL\n" : "009be2d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
