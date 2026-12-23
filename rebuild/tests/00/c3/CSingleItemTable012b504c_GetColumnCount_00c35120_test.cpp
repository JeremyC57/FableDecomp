// CSingleItemTable::GetColumnCount: 1 with an entry, else 0.
#include "../src/compiled/00/c3/CSingleItemTable012b504c_GetColumnCount_00c35120.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c35120 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };
    CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::GetColumnCount(5) == 1);
    CHECK(m[0] == 0x1111 && m[1] == 0x2222 && m[2] == 0x3333 && m[3] == 0x4444);
    m[1] = 0; CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::GetColumnCount(0) == 0 && m[1] == 0);
    std::printf("00c35120_TEST PASS\n");
    return 0;
}
