// Behaviour test for 0x006D6810: CTCHeroExperience::ModifyTrainableStatLevel(stat, change) -- adds the change to the level of that stat
// Every other level and the object stay as they are.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* experience, void* edx, long stat, long change);
#pragma comment(linker, "/alternatename:@Function@16=?ModifyTrainableStatLevel@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z")
int main()
{
    long levels[12], was[12]; char object[0x60];
    for (long stat = 0; stat < 12; ++stat) for (long change = -70000; change <= 70000; change += 35000) {
        for (int i = 0; i < 12; ++i) was[i] = levels[i] = i * 1000 + 17; memset(object, 0x5A, sizeof object); At<long*>(object, 0x24) = levels;
        Function(object, 0, stat, change); was[stat] += change; CHECK(!memcmp(was, levels, sizeof was) && At<long*>(object, 0x24) == levels);
        for (int i = 0; i < (int)sizeof object; ++i) CHECK(i / 4 == 9 || object[i] == 0x5A);
    }
    printf(g_fails ? "006d6810_TEST FAIL\n" : "MODTRAIN_006d6810_OK\n");
    return g_fails ? 1 : 0;
}
