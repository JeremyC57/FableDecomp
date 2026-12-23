// CTCInventoryWeapons::GetWeaponDescriptionString returns the file's own WEAPON_DESCRIPTION_STRING, and the call leaves the object alone.
#include "../src/compiled/00/5c/CTCInventoryWeapons_GetWeaponDescriptionString_005c2de1.cpp"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
const CCharString WEAPON_DESCRIPTION_STRING("x", -1);
const CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventoryWeapons::GetWeaponDescriptionString();
    if (found != &WEAPON_DESCRIPTION_STRING || found == &other || &CTCInventoryWeapons::GetWeaponDescriptionString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_005c2de1_TEST PASS\n");
    return 0;
}
