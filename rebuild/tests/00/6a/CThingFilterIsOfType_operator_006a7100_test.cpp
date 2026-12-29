// Links the row object: CThingFilter_IsOfType: true when the type byte of the thing (+0x10) is the type of the filter.
#include <stdio.h>
#include <string.h>
class CThing;
class CThingFilter_IsOfType { public: unsigned long type; bool operator()(const CThing&) const; };
#define CHECK(x) if (!(x)) { printf("006a7100_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CThingFilter_IsOfType filter;
    unsigned char thing[0x20];
    memset(thing, 9, sizeof thing);
    filter.type = 5; thing[0x10] = 5;
    CHECK(filter(*(const CThing*)thing))
    thing[0x10] = 6;
    CHECK(!filter(*(const CThing*)thing))
    filter.type = 0x105; thing[0x10] = 5;                                      // the byte is widened, the filter's word is whole
    CHECK(!filter(*(const CThing*)thing))
    filter.type = 0xff; thing[0x10] = 0xff;
    CHECK(filter(*(const CThing*)thing))
    printf("006a7100_TEST PASS\n");
    return 0;
}
