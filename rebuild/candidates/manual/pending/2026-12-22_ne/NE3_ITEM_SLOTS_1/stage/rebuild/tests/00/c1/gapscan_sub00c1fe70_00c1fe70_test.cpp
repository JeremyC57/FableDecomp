// Behaviour test for CNamedTableItem::GetKeyType (0x00C1FE70); runs the row's own code: the answer does not depend on the item.
#include "../src/compiled/00/c1/gapscan_sub00c1fe70_00c1fe70.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fe70 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; CHECK(reinterpret_cast<CNamedTableItem*>(m)->CNamedTableItem::GetKeyType() == 3);
    for (int i = 0; i < 8; ++i) m[i] = -1;
    CHECK(reinterpret_cast<CNamedTableItem*>(m)->CNamedTableItem::GetKeyType() == 3);
    std::printf("PASS_00c1fe70\n");
    return 0;
}
