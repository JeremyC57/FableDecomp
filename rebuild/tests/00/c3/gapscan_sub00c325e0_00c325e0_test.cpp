// Behaviour test for 0x00C325E0: PKCTRArray::GetCount answers the word at +0x0C.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c3/gapscan_sub00c325e0_00c325e0.cpp"
static int Check()
{
    long raw[8] = { 1, 2, 3, 41, 5, 6, 7, 8 };
    if (reinterpret_cast<PKCTRArray*>(raw)->PKCTRArray::GetCount() != 41 || raw[3] != 41) return 1;
    raw[3] = 0;
    if (reinterpret_cast<PKCTRArray*>(raw)->PKCTRArray::GetCount() != 0) return 2;
    if (raw[0] != 1 || raw[1] != 2 || raw[2] != 3 || raw[4] != 5) return 3;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c325e0_TEST FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c325e0\n");
    return 0;
}
