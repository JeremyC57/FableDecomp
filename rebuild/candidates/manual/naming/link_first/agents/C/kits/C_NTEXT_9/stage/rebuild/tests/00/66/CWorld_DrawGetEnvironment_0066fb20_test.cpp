// Links the row object: CTCCoopSpirit::GetScore gives the long at +0x10.
#include <stdio.h>
#include <string.h>
class CTCCoopSpirit { public: long GetScore() const; };
#define CHECK(x) if (!(x)) { printf("0066fb20_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long spirit[8];
    for (int i = 0; i < 8; ++i) spirit[i] = 0x100 + i;
    CHECK(((const CTCCoopSpirit*)spirit)->GetScore() == 0x104)
    spirit[4] = 0xffffff85;
    CHECK(((const CTCCoopSpirit*)spirit)->GetScore() == -123)
    printf("PASS CWorld::DrawGetEnvironment 0x0066FB20\n");
    return 0;
}
