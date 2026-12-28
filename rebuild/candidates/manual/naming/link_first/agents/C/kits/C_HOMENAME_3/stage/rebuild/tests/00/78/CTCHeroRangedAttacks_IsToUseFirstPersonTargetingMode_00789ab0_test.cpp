// Behaviour test for 0x00789AB0: CTCHeroRangedAttacks::IsToUseFirstPersonTargetingMode() -- true when the zoom mode index at +0x44 is not -1
// Several numbers around -1 and at the ends; the object stays as it is.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(const void* attacks);
#pragma comment(linker, "/alternatename:@Function@4=?IsToUseFirstPersonTargetingMode@CTCHeroRangedAttacks@@QBE_NXZ")
int main()
{
    static const long numbers[] = { -1, 0, 1, -2, 7, 0x7FFFFFFF, (long)0x80000000, 255, -256 }; char object[0x80], was[sizeof object];
    for (int i = 0; i < (int)(sizeof numbers / sizeof *numbers); ++i) { memset(object, 0xFF, sizeof object); At<long>(object, 0x40) = 5; At<long>(object, 0x44) = numbers[i]; memcpy(was, object, sizeof was); CHECK(Function(object) == (numbers[i] != -1)); CHECK(!memcmp(was, object, sizeof was)); }
    printf(g_fails ? "00789ab0_TEST FAIL\n" : "00789ab0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
