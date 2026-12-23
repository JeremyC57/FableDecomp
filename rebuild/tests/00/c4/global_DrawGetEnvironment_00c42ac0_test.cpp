// GetCount answers the third word, the number of entries, not the capacity.
#include "../src/compiled/00/c4/global_DrawGetEnvironment_00c42ac0.cpp"
#include <cstdio>
#include <new>
#define CHECK(x) if (!(x)) { std::printf("00c42ac0 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 6, 4, 0x4444 }; CTableRow* row = reinterpret_cast<CTableRow*>(m);
    CHECK(row->GetCount() == 4); m[2] = 0; CHECK(row->GetCount() == 0);
    std::printf("AUTO_TINY_00c42ac0_TEST PASS\n");
    return 0;
}
