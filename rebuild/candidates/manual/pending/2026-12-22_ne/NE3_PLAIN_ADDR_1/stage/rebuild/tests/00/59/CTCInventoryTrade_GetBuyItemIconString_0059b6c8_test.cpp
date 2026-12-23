// CTCInventoryTrade::GetBuyItemIconString returns the file's own BUY_ITEM_ICON_STRING, and the call leaves the object alone.
#include "../src/compiled/00/59/CTCInventoryTrade_GetBuyItemIconString_0059b6c8.cpp"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString BUY_ITEM_ICON_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventoryTrade::GetBuyItemIconString();
    if (found != &BUY_ITEM_ICON_STRING || found == &other || &CTCInventoryTrade::GetBuyItemIconString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_0059b6c8_TEST PASS\n");
    return 0;
}
