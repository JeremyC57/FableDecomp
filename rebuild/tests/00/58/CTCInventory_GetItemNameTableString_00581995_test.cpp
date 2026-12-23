// CTCInventory::GetItemNameTableString returns the file's own ITEM_NAME_TABLE_STRING, and the call leaves the object alone.
#include "../src/compiled/00/58/CTCInventory_GetItemNameTableString_00581995.cpp"
#include <cstdio>
#include <cstring>
CCharString::CCharString(const char* text, long length) { std::memset(this, 0, sizeof(*this)); }
CCharString::~CCharString() { }
namespace {
CCharString ITEM_NAME_TABLE_STRING("x", -1);
CCharString other("y", -1);
}
int main()
{
    const CCharString* found = &CTCInventory::GetItemNameTableString();
    if (found != &ITEM_NAME_TABLE_STRING || found == &other || &CTCInventory::GetItemNameTableString() != found) { std::printf("FAIL: another object\n"); return 1; }
    std::printf("AUTO_TINY_00581995_TEST PASS\n");
    return 0;
}
