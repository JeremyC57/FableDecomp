// CSingleItemTable::GetType answers 0x10100.
#include "../src/compiled/00/c3/gapscan_sub00c35180_00c35180.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c35180 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };
    CHECK(reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::GetType() == 0x10100);
    CHECK(m[0] == 0x1111 && m[1] == 0x2222 && m[2] == 0x3333 && m[3] == 0x4444);
    std::printf("PASS_00c35180\n");
    return 0;
}
