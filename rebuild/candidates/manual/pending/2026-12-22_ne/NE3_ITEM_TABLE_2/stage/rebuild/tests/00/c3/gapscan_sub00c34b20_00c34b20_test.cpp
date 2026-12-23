// GetColumnCount answers 1 for every row.
#include "../src/compiled/00/c3/gapscan_sub00c34b20_00c34b20.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c34b20 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CEntryList* table = reinterpret_cast<CEntryList*>(m);
    CHECK(table->CEntryList::GetColumnCount(0) == 1 && table->CEntryList::GetColumnCount(77) == 1);
    CHECK(m[0] == 0x1111 && m[1] == reinterpret_cast<long>(data) && m[2] == 5 && m[3] == 4 && m[4] == 0x5555);
    std::printf("PASS_00c34b20\n");
    return 0;
}
