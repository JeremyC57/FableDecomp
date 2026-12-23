// CTCInventory::GetItemDescriptionString returns the file's own ITEM_DESCRIPTION_STRING, and the call leaves the object alone.
#include "../src/compiled/00/58/CTCInventory_GetItemDescriptionString_005819a1.cpp"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString ITEM_DESCRIPTION_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventory::GetItemDescriptionString();
    if (found != &ITEM_DESCRIPTION_STRING || found == &other || &CTCInventory::GetItemDescriptionString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_005819a1_TEST PASS\n");
    return 0;
}
