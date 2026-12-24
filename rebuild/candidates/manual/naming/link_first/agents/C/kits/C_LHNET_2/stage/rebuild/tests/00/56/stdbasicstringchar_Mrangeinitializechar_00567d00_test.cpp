// Behaviour test for 0x00567D00, on the row's own source: basic_string<char>::_M_range_initialize<char*>, reached through the copy constructor: the text is copied into a block of its own and terminated.
#include "../src/compiled/00/56/stdbasicstringchar_Mrangeinitializechar_00567d00.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::string a("header line"), b(a), none(""), c(none);
    if (!(b == "header line") || b.c_str() == a.c_str() || b.capacity() != 11 || b.c_str()[11] != 0) fails |= 1;
    if (c.size() != 0 || c.c_str() == none.c_str() || c.c_str()[0] != 0) fails |= 2;
    printf(fails ? "00567d00_TEST FAIL %d\n" : "00567d00_TEST PASS\n", fails);
    return fails;
}
