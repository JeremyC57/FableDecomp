// Behaviour test for 0x00569140, on the row's own source: basic_string<char>::_M_assign_dispatch<char*>, reached through operator=(const basic_string&): overwrites in place, then erases the tail or appends the rest.
#include "../src/compiled/00/56/stdbasicstring_Massigndispatch_00569140.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::string a("a longer first text"), b("short"), c("a text that is longer than both of the others"); const char* block = a.c_str();
    a = b;
    if (!(a == "short") || a.c_str() != block || a.c_str()[5] != 0) fails |= 1;
    a = c;
    if (!(a == c.c_str()) || !(c == "a text that is longer than both of the others")) fails |= 2;
    a = a;
    if (!(a == c.c_str())) fails |= 4;
    printf(fails ? "00569140_TEST FAIL %d\n" : "00569140_TEST PASS\n", fails);
    return fails;
}
