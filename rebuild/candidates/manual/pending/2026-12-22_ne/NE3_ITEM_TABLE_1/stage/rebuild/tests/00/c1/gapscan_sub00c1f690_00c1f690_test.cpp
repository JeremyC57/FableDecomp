// CHashedItem::GetKey() const answers the address of the key at +4.
#include "../src/compiled/00/c1/gapscan_sub00c1f690_00c1f690.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c1f690 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };
    const CHashedItem* item = reinterpret_cast<CHashedItem*>(m);
    CHECK(item->CHashedItem::GetKey() == &m[1]);
    CHECK(m[0] == 0x1111 && m[1] == 0x2222 && m[2] == 0x3333 && m[3] == 0x4444);
    std::printf("PASS_00c1f690\n");
    return 0;
}
