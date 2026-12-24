// Behaviour test for 0x00567400, on the row's own source: basic_string<char>::append<char*>, reached through append(const basic_string&) and assignment: grows when the text does not fit, else appends in place.
#include "../src/compiled/00/56/stdbasicstring_append_00567400.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::string a("abc"), tail("0123456789"), empty(""), big;
    big.reserve(40); const char* block = big.c_str();
    a = tail;                                               // longer: _M_assign_dispatch<char*> appends the rest
    if (!(a == "0123456789") || a.c_str() == tail.c_str()) fails |= 1;
    big = tail;                                             // fits: same block
    if (!(big == "0123456789") || big.c_str() != block) fails |= 2;
    a = empty;
    if (a.size() != 0 || a.c_str()[0] != 0) fails |= 4;
    printf(fails ? "00567400_TEST FAIL %d\n" : "00567400_TEST PASS\n", fails);
    return fails;
}
