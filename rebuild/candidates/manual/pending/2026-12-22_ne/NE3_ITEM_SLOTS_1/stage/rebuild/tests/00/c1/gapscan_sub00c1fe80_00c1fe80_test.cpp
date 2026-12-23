// Behaviour test for CNamedTableItem::GetName (0x00C1FE80); runs the row's own code: the address of what the item keeps at +0x18; nothing is written.
#include "../src/compiled/00/c1/gapscan_sub00c1fe80_00c1fe80.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fe80 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    CNamedTableItem* item = reinterpret_cast<CNamedTableItem*>(m);
    CHECK(static_cast<const void*>(&item->CNamedTableItem::GetName()) == &m[6]);
    for (int i = 0; i < 8; ++i) CHECK(m[i] == 0x1111 * (i + 1));
    std::printf("PASS_00c1fe80\n");
    return 0;
}
