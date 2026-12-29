// Links the row object: CThingAICreature::GetWanderWithInformation gives bit 3 of the byte at +0x1C8.
#include <stdio.h>
#include <string.h>
class CThingAICreature { public: bool GetWanderWithInformation() const; };
#define CHECK(x) if (!(x)) { printf("008300e0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static unsigned char thing[0x200];
    for (int byte = 0; byte < 256; ++byte) {
        memset(thing, ~byte, sizeof thing);
        thing[0x1c8] = (unsigned char)byte;
        bool answer = ((const CThingAICreature*)thing)->GetWanderWithInformation();
        CHECK(*(unsigned char*)&answer == ((byte & 8) ? 1 : 0) && thing[0x1c8] == byte)
    }
    printf("CANCOLLIDE_OK\n");
    return 0;
}
