// CSingleRowTable::GetType answers 0x20100.
#include "../src/compiled/00/c3/gapscan_sub00c34af0_00c34af0.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c34af0 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CSingleRowTable* table = reinterpret_cast<CSingleRowTable*>(m);
    CHECK(table->CSingleRowTable::GetType() == 0x20100);
    CHECK(m[0] == 0x1111 && m[1] == reinterpret_cast<long>(data) && m[2] == 5 && m[3] == 4 && m[4] == 0x5555);
    std::printf("PASS_00c34af0\n");
    return 0;
}
