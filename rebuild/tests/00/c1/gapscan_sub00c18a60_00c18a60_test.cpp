// Behaviour test for 0x00C18A60: PKCTRRedblackTree::MorphToTree does nothing.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c1/gapscan_sub00c18a60_00c18a60.cpp"
static int Check()
{
    static unsigned char raw[64]; std::memset(raw, 0x5a, sizeof raw);
    long argument = 77;
    reinterpret_cast<PKCTRRedblackTree*>(raw + 8)->PKCTRRedblackTree::MorphToTree(&argument);
    if (argument != 77) return 1;
    for (int i = 0; i < 64; ++i) if (raw[i] != 0x5a) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c18a60_TEST FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c18a60\n");
    return 0;
}
