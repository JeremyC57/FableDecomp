// CTCInventoryClothing::GetClothingIconString returns the file's own CLOTHING_ICON_STRING, and the call leaves the object alone.
#include "../src/compiled/00/5b/CTCInventoryClothing_GetClothingIconString_005b34bb.cpp"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString CLOTHING_ICON_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventoryClothing::GetClothingIconString();
    if (found != &CLOTHING_ICON_STRING || found == &other || &CTCInventoryClothing::GetClothingIconString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_005b34bb_TEST PASS\n");
    return 0;
}
