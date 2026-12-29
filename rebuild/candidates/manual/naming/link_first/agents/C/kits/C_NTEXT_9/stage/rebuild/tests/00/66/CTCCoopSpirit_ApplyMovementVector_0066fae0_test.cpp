// Links the row object: CTCCoopSpirit::ApplyMovementVector copies the three words of the vector to +0x18.
#include <stdio.h>
#include <string.h>
class C3DVector;
class CTCCoopSpirit { public: void ApplyMovementVector(const C3DVector& vector); };
#define CHECK(x) if (!(x)) { printf("0066fae0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long spirit[12], before[12];
    unsigned long vector[4] = { 0x3f800000, 0xc0200000, 0x7fc12345, 0x11111111 };
    memset(spirit, 0x5a, sizeof spirit); memcpy(before, spirit, sizeof spirit);
    ((CTCCoopSpirit*)spirit)->ApplyMovementVector(*(const C3DVector*)vector);
    CHECK(spirit[6] == 0x3f800000 && spirit[7] == 0xc0200000 && spirit[8] == 0x7fc12345)
    CHECK(vector[0] == 0x3f800000 && vector[1] == 0xc0200000 && vector[2] == 0x7fc12345)
    memcpy(spirit + 6, before + 6, 12);
    CHECK(memcmp(spirit, before, sizeof spirit) == 0)
    printf("PASS CTCCoopSpirit::ApplyMovementVector 0x0066FAE0\n");
    return 0;
}
