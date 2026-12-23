// CTCInventory::GetItemIconString returns the file's own ITEM_ICON_STRING, and the call leaves the object alone.
#include "../src/compiled/00/58/CTCInventory_GetItemIconString_0058199b.cpp"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString ITEM_ICON_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventory::GetItemIconString();
    if (found != &ITEM_ICON_STRING || found == &other || &CTCInventory::GetItemIconString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_0058199b_TEST PASS\n");
    return 0;
}
