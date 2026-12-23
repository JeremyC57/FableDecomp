// Behaviour test for CTCWeapon::IncrementNumThingsKilled (0x005DA680); runs the row's own code: only a living thing with type flag 8 counts.
#include "../src/compiled/00/5d/CTCWeapon_IncrementNumThingsKilled_005da680.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("005da680 FAIL: %s\n", #x); return 1; }
int main()
{
    long weaponBytes[sizeof(CTCWeapon) / 4], thingBytes[sizeof(CThing) / 4 + 1];
    std::memset(weaponBytes, 0, sizeof weaponBytes); std::memset(thingBytes, 0, sizeof thingBytes);
    CTCWeapon* weapon = reinterpret_cast<CTCWeapon*>(weaponBytes); CThing* thing = reinterpret_cast<CThing*>(thingBytes);
    unsigned char* raw = reinterpret_cast<unsigned char*>(thingBytes);
    raw[0x6c] = 0x08; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 1);
    raw[0x91] = 0xfe; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // the other bits of +0x91 do not matter
    raw[0x91] = 0x01; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // dead
    raw[0x91] = 0; raw[0x6c] = 0xf7; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // without flag 8
    weapon->IncrementNumThingsKilled(0); CHECK(weaponBytes[7] == 2);
    raw[0x6c] = 0xff; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 3);
    for (int i = 0; i < 10; ++i) CHECK(i == 7 || weaponBytes[i] == 0);
    std::printf("OK_0x005da680\n");
    return 0;
}
