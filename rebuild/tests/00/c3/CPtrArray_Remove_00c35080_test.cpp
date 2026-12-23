// Remove takes the last slot with the value out and closes the gap; an absent value still lowers the count.
#include "../src/compiled/00/c3/CPtrArray_Remove_00c35080.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c35080 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 4, 4, 0x4444 }; CPtrArray<CTableRow*>* rows = reinterpret_cast<CPtrArray<CTableRow*>*>(m);
    data[0] = 0x30; rows->Remove(reinterpret_cast<CTableRow*>(0x30));
    CHECK(m[2] == 3 && data[0] == 0x30 && data[1] == 0x20 && data[2] == 0x40 && m[1] == 4);
    rows->Remove(reinterpret_cast<CTableRow*>(0x40)); CHECK(m[2] == 2 && data[1] == 0x20);
    data[0] = 0x10; data[1] = 0x20; data[2] = 0x30; data[3] = 0x40; m[2] = 4; rows->Remove(reinterpret_cast<CTableRow*>(0x10)); CHECK(m[2] == 3 && data[0] == 0x20 && data[1] == 0x30 && data[2] == 0x40);
    m[2] = 1; rows->Remove(reinterpret_cast<CTableRow*>(0x20)); CHECK(m[2] == 0);
    std::printf("00c35080_TEST PASS\n");
    return 0;
}
