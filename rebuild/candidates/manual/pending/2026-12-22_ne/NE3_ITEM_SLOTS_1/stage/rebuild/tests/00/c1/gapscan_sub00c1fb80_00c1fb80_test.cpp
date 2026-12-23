// Behaviour test for CHashedListItem::GetKeyType (0x00C1FB80); runs the row's own code: the answer does not depend on the item.
#include "../src/compiled/00/c1/gapscan_sub00c1fb80_00c1fb80.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fb80 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; CHECK(reinterpret_cast<CHashedListItem*>(m)->CHashedListItem::GetKeyType() == 2);
    for (int i = 0; i < 8; ++i) m[i] = -1;
    CHECK(reinterpret_cast<CHashedListItem*>(m)->CHashedListItem::GetKeyType() == 2);
    std::printf("PASS_00c1fb80\n");
    return 0;
}
