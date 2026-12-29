// Links the row object: CTCTrapBase::ManualTrigger triggers when the trap is active (+0x58) and its fade (+0x38) is not.
#include <stdio.h>
#include <string.h>
class CTCTrapBase { public: void ManualTrigger(); protected: void Trigger(); };
static int g_calls; static const void* g_this;
void CTCTrapBase::Trigger() { ++g_calls; g_this = this; }
#define CHECK(x) if (!(x)) { printf("00788388_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned char trap[0x60];
    memset(trap, 1, sizeof trap); trap[0x38] = 0;
    ((CTCTrapBase*)trap)->ManualTrigger();
    CHECK(g_calls == 1 && g_this == trap)
    trap[0x38] = 1;
    ((CTCTrapBase*)trap)->ManualTrigger();
    CHECK(g_calls == 1)
    trap[0x38] = 0; trap[0x58] = 0;
    ((CTCTrapBase*)trap)->ManualTrigger();
    CHECK(g_calls == 1)
    memset(trap, 0, sizeof trap); trap[0x58] = 1;
    ((CTCTrapBase*)trap)->ManualTrigger();
    CHECK(g_calls == 2)
    printf("00788388_TEST PASS\n");
    return 0;
}
