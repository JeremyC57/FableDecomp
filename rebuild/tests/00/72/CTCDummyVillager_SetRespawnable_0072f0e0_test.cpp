// Links the row object: CTCDummyVillager::SetRespawnable writes the one byte at +0x48.
#include <stdio.h>
#include <string.h>
class CTCDummyVillager { public: void SetRespawnable(bool respawnable); };
#define CHECK(x) if (!(x)) { printf("0072f0e0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned char villager[0x60], before[0x60];
    memset(villager, 0x5a, sizeof villager); memcpy(before, villager, sizeof villager);
    ((CTCDummyVillager*)villager)->SetRespawnable(true);
    CHECK(villager[0x48] == 1)
    ((CTCDummyVillager*)villager)->SetRespawnable(false);
    CHECK(villager[0x48] == 0)
    villager[0x48] = 0x5a;
    CHECK(memcmp(villager, before, sizeof villager) == 0)
    printf("CTCPhysicsNavigator_0072f0e0_TEST PASS\n");
    return 0;
}
