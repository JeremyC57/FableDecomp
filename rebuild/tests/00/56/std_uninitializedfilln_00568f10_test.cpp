// Behaviour test for 0x00568F10, on the row's own source: std::__uninitialized_fill_n of strings copy-constructs n copies into raw storage and returns its end.
#include "../src/compiled/00/56/std_uninitializedfilln_00568f10.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::string x("fill");
    static char raw[4 * sizeof(std::string)]; memset(raw, 0x5a, sizeof raw); std::string* to = (std::string*)raw;
    if (std::__uninitialized_fill_n(to, 3u, x, std::__false_type()) != to + 3) fails |= 1;
    if (!(to[0] == "fill") || !(to[1] == "fill") || !(to[2] == "fill") || to[0].c_str() == to[1].c_str() || to[0].c_str() == x.c_str()) fails |= 2;
    if (raw[3 * sizeof(std::string)] != 0x5a || std::__uninitialized_fill_n(to + 3, 0u, x, std::__false_type()) != to + 3) fails |= 4;
    printf(fails ? "00568f10_TEST FAIL %d\n" : "00568f10_TEST PASS\n", fails);
    return fails;
}
