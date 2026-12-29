// Links the row object: CTCCoopSpirit::AddExperience adds to the long at +0x10 and to nothing else.
#include <stdio.h>
#include <string.h>
class CTCCoopSpirit { public: void AddExperience(long amount); };
#define CHECK(x) if (!(x)) { printf("0066fb00_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long spirit[8], before[8];
    memset(spirit, 0x5a, sizeof spirit); memcpy(before, spirit, sizeof spirit);
    spirit[4] = 100;
    ((CTCCoopSpirit*)spirit)->AddExperience(25);
    CHECK(spirit[4] == 125)
    ((CTCCoopSpirit*)spirit)->AddExperience(-40);
    CHECK(spirit[4] == 85)
    ((CTCCoopSpirit*)spirit)->AddExperience(0);
    CHECK(spirit[4] == 85)
    spirit[4] = before[4];
    CHECK(memcmp(spirit, before, sizeof spirit) == 0)
    printf("PASS CTCCoopSpirit::AddExperience 0x0066FB00\n");
    return 0;
}
