// Links the row object: CTCCreatureGroupBoastingCrowd::OnNoBoastsRemain asks for the way back only when the crowd state (+0x2C) is not 0.
#include <stdio.h>
#include <string.h>
class CTCCreatureGroupBoastingCrowd { public: void OnNoBoastsRemain(); void OnHeroLeaveBoastingArea(); };
static int g_calls; static const void* g_this;
void CTCCreatureGroupBoastingCrowd::OnHeroLeaveBoastingArea() { ++g_calls; g_this = this; }
#define CHECK(x) if (!(x)) { printf("00784b20_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long crowd[20];
    for (int i = 0; i < 20; ++i) crowd[i] = 1;
    crowd[11] = 0;
    ((CTCCreatureGroupBoastingCrowd*)crowd)->OnNoBoastsRemain();
    CHECK(g_calls == 0)
    for (int j = 0; j < 20; ++j) crowd[j] = 0;
    crowd[11] = 3;
    ((CTCCreatureGroupBoastingCrowd*)crowd)->OnNoBoastsRemain();
    CHECK(g_calls == 1 && g_this == crowd && crowd[11] == 3)
    printf("RB_784b20_OK\n");
    return 0;
}
