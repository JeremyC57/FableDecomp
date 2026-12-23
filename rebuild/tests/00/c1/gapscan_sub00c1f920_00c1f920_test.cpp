// Behaviour test for CKeyedListItem::GetKeyType (0x00C1F920); runs the row's own code: the answer does not depend on the item.
#include "../src/compiled/00/c1/gapscan_sub00c1f920_00c1f920.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1f920 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; CHECK(reinterpret_cast<CKeyedListItem*>(m)->CKeyedListItem::GetKeyType() == 1);
    for (int i = 0; i < 8; ++i) m[i] = -1;
    CHECK(reinterpret_cast<CKeyedListItem*>(m)->CKeyedListItem::GetKeyType() == 1);
    std::printf("PASS_00c1f920\n");
    return 0;
}
