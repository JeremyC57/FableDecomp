// CTCInventoryClothing::GetClothingTitleString returns the file's own CLOTHING_TITLE_STRING, and the call leaves the object alone.
#include "../src/compiled/00/5b/CTCInventoryClothing_GetClothingTitleString_005b34c7.cpp"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString CLOTHING_TITLE_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventoryClothing::GetClothingTitleString();
    if (found != &CLOTHING_TITLE_STRING || found == &other || &CTCInventoryClothing::GetClothingTitleString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_005b34c7_TEST PASS\n");
    return 0;
}
