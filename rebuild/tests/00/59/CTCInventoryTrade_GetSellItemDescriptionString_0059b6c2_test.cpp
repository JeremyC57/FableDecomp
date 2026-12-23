// CTCInventoryTrade::GetSellItemDescriptionString returns the file's own SELL_ITEM_DESC_STRING, and the call leaves the object alone.
#include "../src/compiled/00/59/CTCInventoryTrade_GetSellItemDescriptionString_0059b6c2.cpp"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString SELL_ITEM_DESC_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventoryTrade::GetSellItemDescriptionString();
    if (found != &SELL_ITEM_DESC_STRING || found == &other || &CTCInventoryTrade::GetSellItemDescriptionString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_0059b6c2_TEST PASS\n");
    return 0;
}
