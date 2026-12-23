// GetAt answers the entry of the row; the column is not read.
#include "../src/compiled/00/c3/unattributed_GetItemAt00c34b60_00c34b60.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c34b60 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CEntryList* table = reinterpret_cast<CEntryList*>(m);
    CHECK(table->CEntryList::GetAt(2, 77) == reinterpret_cast<CTableEntry*>(0x30) && table->CEntryList::GetAt(0, 1) == reinterpret_cast<CTableEntry*>(0x10));
    CHECK(m[0] == 0x1111 && m[1] == reinterpret_cast<long>(data) && m[2] == 5 && m[3] == 4 && m[4] == 0x5555);
    std::printf("00c34b60_TEST PASS\n");
    return 0;
}
