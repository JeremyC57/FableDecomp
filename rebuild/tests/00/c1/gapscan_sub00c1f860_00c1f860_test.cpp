// Behaviour test for CKeyedRowItem::GetKeyType (0x00C1F860); runs the row's own code: the answer does not depend on the item.
#include "../src/compiled/00/c1/gapscan_sub00c1f860_00c1f860.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1f860 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; CHECK(reinterpret_cast<CKeyedRowItem*>(m)->CKeyedRowItem::GetKeyType() == 1);
    for (int i = 0; i < 8; ++i) m[i] = -1;
    CHECK(reinterpret_cast<CKeyedRowItem*>(m)->CKeyedRowItem::GetKeyType() == 1);
    std::printf("PASS_00c1f860\n");
    return 0;
}
