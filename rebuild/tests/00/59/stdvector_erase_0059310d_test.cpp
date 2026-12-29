// Behaviour test for 0x0059310D: std::vector<CTCInventory::CContextSensitiveItem>::erase(iterator): the elements behind move down by one, the end goes back by one
// linked with the row's own object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SElement { long Field[3]; };
struct SVector { SElement* Start; SElement* Finish; SElement* EndOfStorage; };
extern "C" SElement* __fastcall Function(SVector* self, int, SElement* position);
#pragma comment(linker, "/alternatename:@Function@12=?erase@?$vector@VCContextSensitiveItem@CTCInventory@@V?$allocator@VCContextSensitiveItem@CTCInventory@@@std@@@std@@QAEPAVCContextSensitiveItem@CTCInventory@@PAV34@@Z")
static SElement g_e[8];
static void Erase(int count, int at)                                           // the vector is g_e[1] .. g_e[count]
{
    int i, k;
    for (i = 0; i < 8; ++i) for (k = 0; k < 3; ++k) g_e[i].Field[k] = 100 * i + k;
    SVector v = { g_e + 1, g_e + 1 + count, g_e + 7 };
    CHECK(Function(&v, 0, g_e + 1 + at) == g_e + 1 + at);
    CHECK(v.Start == g_e + 1 && v.Finish == g_e + count && v.EndOfStorage == g_e + 7);
    for (i = 0; i < 8; ++i) { int from = i > at && i < count ? i + 1 : i; for (k = 0; k < 3; ++k) CHECK(g_e[i].Field[k] == 100 * from + k); }
}
int main()
{
    Erase(5, 0); Erase(5, 2); Erase(5, 3); Erase(5, 4); Erase(1, 0); Erase(2, 0); Erase(2, 1);                       // first, middle, last but one, last, the only one
    printf(g_fails ? "0059310d_TEST FAIL\n" : "0059310d_TEST PASS\n");
    return g_fails ? 1 : 0;
}
