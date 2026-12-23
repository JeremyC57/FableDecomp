// Behaviour test for CNamedRowItem::GetName (0x00C1FD40); runs the row's own code: the address of what the item keeps at +0x18; nothing is written.
#include "../src/compiled/00/c1/gapscan_sub00c1fd40_00c1fd40.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fd40 FAIL: %s\n", #x); return 1; }
int main()
{
    static long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    CNamedRowItem* item = reinterpret_cast<CNamedRowItem*>(m);
    CHECK(static_cast<const void*>(&item->CNamedRowItem::GetName()) == &m[6]);
    for (int i = 0; i < 8; ++i) CHECK(m[i] == 0x1111 * (i + 1));
    std::printf("PASS_00c1fd40\n");
    return 0;
}
