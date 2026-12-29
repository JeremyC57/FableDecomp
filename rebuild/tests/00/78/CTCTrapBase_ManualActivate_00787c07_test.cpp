// Links the row object: CTCTrapBase::ManualActivate writes 1 to the byte at +0x58.
#include <stdio.h>
#include <string.h>
class CTCTrapBase { public: void ManualActivate(); };
#define CHECK(x) if (!(x)) { printf("00787c07_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned char trap[0x60], before[0x60];
    memset(trap, 0x5a, sizeof trap); memcpy(before, trap, sizeof trap);
    ((CTCTrapBase*)trap)->ManualActivate();
    CHECK(trap[0x58] == 1)
    trap[0x58] = 0x5a;
    CHECK(memcmp(trap, before, sizeof trap) == 0)
    printf("OK_00787c07\n");
    return 0;
}
