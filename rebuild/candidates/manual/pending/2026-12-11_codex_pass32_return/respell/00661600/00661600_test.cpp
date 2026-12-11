#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
class CTCPerceiveThing {
public:
    bool IsThingPerceived() const;
};
#else
#include "00661600.cpp"
#endif

int main()
{
    unsigned long storage[64];
    unsigned char* flags = reinterpret_cast<unsigned char*>(storage);
    const CTCPerceiveThing* component = reinterpret_cast<const CTCPerceiveThing*>(storage);
    for (unsigned adjacent = 0; adjacent < 2; ++adjacent) {
        memset(storage, adjacent, sizeof(storage));
        for (unsigned sight = 0; sight < 2; ++sight) {
            for (unsigned smell = 0; smell < 2; ++smell) {
                flags[0x2d] = static_cast<unsigned char>(sight);
                flags[0x31] = static_cast<unsigned char>(smell);
                if (component->IsThingPerceived() != (sight != 0 || smell != 0)) return 1;
            }
        }
    }
    puts("00661600_TEST PASS");
    return 0;
}
