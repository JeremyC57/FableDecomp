// CSingleItemTable::Insert: -2 past row 0, -1 when the table is occupied, else 0 and the entry is stored.
#include "../src/compiled/00/c3/CSingleItemTable012b504c_Insert_00c350f0.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c350f0 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[3] = { 0x1111, 0, 0x3333 }; CTableEntry* a = reinterpret_cast<CTableEntry*>(0x10); CTableEntry* b = reinterpret_cast<CTableEntry*>(0x20);
    CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::Insert(1, a) == -2 && m[1] == 0);
    CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::Insert(0xffffffff, a) == -2 && m[1] == 0);
    CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::Insert(0, a) == 0 && m[1] == 0x10);
    CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::Insert(0, b) == -1 && m[1] == 0x10);
    CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::Insert(1, b) == -2 && m[1] == 0x10);
    CHECK(m[0] == 0x1111 && m[2] == 0x3333);
    std::printf("00c350f0_TEST PASS\n");
    return 0;
}
