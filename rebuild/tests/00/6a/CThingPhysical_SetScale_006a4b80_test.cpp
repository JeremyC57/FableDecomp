// Links the row object: CThingPhysical::SetScale stores the scale at +0x9C and hands it to the component at +0x64.
#include <stdio.h>
#include <string.h>
namespace NGraphicAppearance { class CTCGraphicAppearance { public: void SetScale(float scale); }; }
static int g_calls; static const void* g_this; static float g_scale;
void NGraphicAppearance::CTCGraphicAppearance::SetScale(float scale) { ++g_calls; g_this = this; g_scale = scale; }
class CThingPhysical { public: void SetScale(float scale); };
#define CHECK(x) if (!(x)) { printf("006a4b80_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long thing[48], before[48];
    for (int i = 0; i < 48; ++i) before[i] = thing[i] = 0x1000 + i;
    thing[25] = 0;
    ((CThingPhysical*)thing)->SetScale(3.5f);
    CHECK(*(float*)&thing[39] == 3.5f && g_calls == 0)
    thing[25] = 0x01234560;
    ((CThingPhysical*)thing)->SetScale(7.25f);
    CHECK(*(float*)&thing[39] == 7.25f && g_calls == 1 && g_this == (void*)0x01234560 && g_scale == 7.25f)
    thing[25] = before[25]; thing[39] = before[39];
    CHECK(memcmp(thing, before, sizeof thing) == 0)
    printf("006a4b80_TEST PASS\n");
    return 0;
}
