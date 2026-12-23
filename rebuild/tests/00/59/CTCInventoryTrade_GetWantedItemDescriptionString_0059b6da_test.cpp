// CTCInventoryTrade::GetWantedItemDescriptionString returns the file's own WANTED_ITEM_DESC_STRING, and the call leaves the object alone.
#include "../src/compiled/00/59/CTCInventoryTrade_GetWantedItemDescriptionString_0059b6da.cpp"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString WANTED_ITEM_DESC_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventoryTrade::GetWantedItemDescriptionString();
    if (found != &WANTED_ITEM_DESC_STRING || found == &other || &CTCInventoryTrade::GetWantedItemDescriptionString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_0059b6da_TEST PASS\n");
    return 0;
}
