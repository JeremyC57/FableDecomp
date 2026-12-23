// Behaviour test for CNamedRowItem::GetKeyType (0x00C1FD30); runs the row's own code: the answer does not depend on the item.
#include "../src/compiled/00/c1/gapscan_sub00c1fd30_00c1fd30.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fd30 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; CHECK(reinterpret_cast<CNamedRowItem*>(m)->CNamedRowItem::GetKeyType() == 3);
    for (int i = 0; i < 8; ++i) m[i] = -1;
    CHECK(reinterpret_cast<CNamedRowItem*>(m)->CNamedRowItem::GetKeyType() == 3);
    std::printf("PASS_00c1fd30\n");
    return 0;
}
