// CTCInventoryWeapons::GetWeaponTitleString returns the file's own WEAPON_TITLE_STRING, and the call leaves the object alone.
#include "../src/compiled/00/5c/CTCInventoryWeapons_GetWeaponTitleString_005c2de7.cpp"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString WEAPON_TITLE_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventoryWeapons::GetWeaponTitleString();
    if (found != &WEAPON_TITLE_STRING || found == &other || &CTCInventoryWeapons::GetWeaponTitleString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_005c2de7_TEST PASS\n");
    return 0;
}
