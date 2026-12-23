// Behaviour test for CKeyedTableItem::GetTable (0x00C1F9D0); runs the row's own code: the address of what the item keeps at +0x08; nothing is written.
#include "../src/compiled/00/c1/gapscan_sub00c1f9d0_00c1f9d0.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1f9d0 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    CKeyedTableItem* item = reinterpret_cast<CKeyedTableItem*>(m);
    CHECK(static_cast<const void*>(item->CKeyedTableItem::GetTable()) == &m[2]);
    for (int i = 0; i < 8; ++i) CHECK(m[i] == 0x1111 * (i + 1));
    std::printf("PASS_00c1f9d0\n");
    return 0;
}
