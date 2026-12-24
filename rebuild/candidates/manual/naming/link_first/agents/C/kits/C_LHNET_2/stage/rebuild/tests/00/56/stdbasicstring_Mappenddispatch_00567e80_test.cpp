// Behaviour test for 0x00567E80, on the row's own source: basic_string<char>::_M_append_dispatch<char*>, reached through append(char*, char*): the range goes behind the text.
#include "../src/compiled/00/56/stdbasicstring_Mappenddispatch_00567e80.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    char tail[] = "0123456789"; std::string s("ab");
    std::string& r = s.append(tail, tail + 10);
    if (&r != &s || !(s == "ab0123456789")) fails |= 1;
    s.append(tail + 3, tail + 3); s.append(tail, tail + 1);
    if (!(s == "ab01234567890")) fails |= 2;
    printf(fails ? "00567e80_TEST FAIL %d\n" : "00567e80_TEST PASS\n", fails);
    return fails;
}
