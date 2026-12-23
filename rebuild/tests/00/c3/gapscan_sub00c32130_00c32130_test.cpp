// Behaviour test for 0x00C32130: PKCTRArray::IsArray answers 1 and touches nothing.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c3/gapscan_sub00c32130_00c32130.cpp"
static int Check()
{
    static unsigned char raw[64]; std::memset(raw, 0x5a, sizeof raw);
    int answer = reinterpret_cast<PKCTRArray*>(raw + 8)->PKCTRArray::IsArray();
    if (answer != 1) return 1;
    for (int i = 0; i < 64; ++i) if (raw[i] != 0x5a) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c32130_TEST FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c32130\n");
    return 0;
}
