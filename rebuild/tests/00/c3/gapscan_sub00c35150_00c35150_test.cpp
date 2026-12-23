// CSingleItemTable::GetByIndex answers the entry whatever it is asked for.
#include "../src/compiled/00/c3/gapscan_sub00c35150_00c35150.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c35150 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };
    CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::GetByIndex(6) == reinterpret_cast<CTableEntry*>(0x2222));
    CHECK(m[0] == 0x1111 && m[1] == 0x2222 && m[2] == 0x3333 && m[3] == 0x4444);
    m[1] = 0; CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::GetByIndex(6) == 0);
    std::printf("PASS_00c35150\n");
    return 0;
}
