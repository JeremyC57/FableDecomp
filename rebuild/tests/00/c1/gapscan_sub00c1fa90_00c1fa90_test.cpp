// Behaviour test for CHashedRowItem::GetTable (0x00C1FA90); runs the row's own code: the address of what the item keeps at +0x08; nothing is written.
#include "../src/compiled/00/c1/gapscan_sub00c1fa90_00c1fa90.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fa90 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    CHashedRowItem* item = reinterpret_cast<CHashedRowItem*>(m);
    CHECK(static_cast<const void*>(item->CHashedRowItem::GetTable()) == &m[2]);
    for (int i = 0; i < 8; ++i) CHECK(m[i] == 0x1111 * (i + 1));
    std::printf("PASS_00c1fa90\n");
    return 0;
}
