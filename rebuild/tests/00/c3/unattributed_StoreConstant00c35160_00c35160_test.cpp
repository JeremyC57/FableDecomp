// CSingleItemTable::Remove clears the entry whatever it is asked for, and nothing else.
#include "../src/compiled/00/c3/unattributed_StoreConstant00c35160_00c35160.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c35160 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };
    reinterpret_cast<CSingleItemTable*>(m)->CSingleItemTable::Remove(3, 5);
    CHECK(m[0] == 0x1111 && m[1] == 0 && m[2] == 0x3333 && m[3] == 0x4444);
    std::printf("00c35160_TEST PASS\n");
    return 0;
}
