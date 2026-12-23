// Behaviour test for CKeyedTableItem::GetKeyType (0x00C1F9E0); runs the row's own code: the answer does not depend on the item.
#include "../src/compiled/00/c1/gapscan_sub00c1f9e0_00c1f9e0.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1f9e0 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; CHECK(reinterpret_cast<CKeyedTableItem*>(m)->CKeyedTableItem::GetKeyType() == 1);
    for (int i = 0; i < 8; ++i) m[i] = -1;
    CHECK(reinterpret_cast<CKeyedTableItem*>(m)->CKeyedTableItem::GetKeyType() == 1);
    std::printf("PASS_00c1f9e0\n");
    return 0;
}
