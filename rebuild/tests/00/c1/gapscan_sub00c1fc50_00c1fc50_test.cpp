// Behaviour test for CHashedTableItem::GetTable (0x00C1FC50); runs the row's own code: the address of what the item keeps at +0x08; nothing is written.
#include "../src/compiled/00/c1/gapscan_sub00c1fc50_00c1fc50.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fc50 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    CHashedTableItem* item = reinterpret_cast<CHashedTableItem*>(m);
    CHECK(static_cast<const void*>(item->CHashedTableItem::GetTable()) == &m[2]);
    for (int i = 0; i < 8; ++i) CHECK(m[i] == 0x1111 * (i + 1));
    std::printf("PASS_00c1fc50\n");
    return 0;
}
