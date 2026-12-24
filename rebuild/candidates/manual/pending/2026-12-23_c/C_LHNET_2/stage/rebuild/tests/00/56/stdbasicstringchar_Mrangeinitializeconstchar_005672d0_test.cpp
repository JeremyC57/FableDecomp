// Behaviour test for 0x005672D0, on the row's own source: basic_string<char>::_M_range_initialize<const char*>, reached through basic_string(const char*): the range is copied into a block of its own and terminated.
#include "../src/compiled/00/56/stdbasicstringchar_Mrangeinitializeconstchar_005672d0.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    char text[] = "GET /index";
    std::string a(text), empty("");
    text[0] = 'X';                                          // the string owns its block
    if (a.size() != 10 || memcmp(a.c_str(), "GET /index", 11) != 0 || a.capacity() != 10) fails |= 1;
    if (empty.size() != 0 || empty.c_str()[0] != 0) fails |= 2;
    printf(fails ? "005672d0_TEST FAIL %d\n" : "005672d0_TEST PASS\n", fails);
    return fails;
}
