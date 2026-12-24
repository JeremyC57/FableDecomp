// Behaviour test for 0x00568E70, on the row's own source: std::__uninitialized_copy of strings copy-constructs the range into raw storage and returns its end.
#include "../src/compiled/00/56/std_uninitializedcopy_00568e70.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::string from[3] = { std::string("one"), std::string(""), std::string("three") };
    static char raw[4 * sizeof(std::string)]; memset(raw, 0x5a, sizeof raw); std::string* to = (std::string*)raw;
    if (std::__uninitialized_copy(from, from + 3, to, std::__false_type()) != to + 3) fails |= 1;
    if (!(to[0] == "one") || to[1].size() != 0 || !(to[2] == "three") || to[0].c_str() == from[0].c_str()) fails |= 2;
    if (raw[3 * sizeof(std::string)] != 0x5a || std::__uninitialized_copy(from, from, to + 3, std::__false_type()) != to + 3) fails |= 4;
    printf(fails ? "00568e70_TEST FAIL %d\n" : "00568e70_TEST PASS\n", fails);
    return fails;
}
