// Behaviour test for 0x006D6340: CTCHeroExperience::ApplyPenaltyForDeath() -- takes half of the unspent experience off the unspent and off the total points
// Halves are cut towards zero, also below zero.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ApplyPenaltyForDeath@CTCHeroExperience@@QAEXXZ")
int main()
{
    static const long points[] = { 0, 1, 2, 3, 999, 1000, 0x7FFFFFFF, -1, -2, -3, -1001 };
    for (int k = 0; k < 11; ++k) {
        long object[8]; memset(object, 0x5A, sizeof object); object[4] = 5000; object[5] = points[k]; Function(object); long half = points[k] / 2;
        CHECK(object[4] == 5000 - half && object[5] == points[k] - half); for (int i = 0; i < 8; ++i) CHECK(i == 4 || i == 5 || object[i] == 0x5A5A5A5A);
    }
    printf(g_fails ? "006d6340_TEST FAIL\n" : "006d6340_TEST PASS\n");
    return g_fails ? 1 : 0;
}
