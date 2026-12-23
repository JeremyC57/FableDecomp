// Behaviour test for CKeyedRowItem::GetKey (0x00C1F830); runs the row's own code: the address of what the item keeps at +0x04; nothing is written.
#include "../src/compiled/00/c1/gapscan_sub00c1f830_00c1f830.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1f830 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    const CKeyedRowItem* item = reinterpret_cast<CKeyedRowItem*>(m);
    CHECK(static_cast<const void*>(item->CKeyedRowItem::GetKey()) == &m[1]);
    for (int i = 0; i < 8; ++i) CHECK(m[i] == 0x1111 * (i + 1));
    std::printf("PASS_00c1f830\n");
    return 0;
}
