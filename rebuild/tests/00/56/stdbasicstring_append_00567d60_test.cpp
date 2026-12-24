// Behaviour test for 0x00567D60, on the row's own source: basic_string<char>::append<const char*>, reached through assign(const char*, const char*): appends in place when the text fits, else grows.
#include "../src/compiled/00/56/stdbasicstring_append_00567d60.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    const char* text = "0123456789abcdef";
    std::string a("xy"), big;
    big.reserve(40); const char* block = big.c_str();
    a.assign(text, text + 16);
    if (a.size() != 16 || strcmp(a.c_str(), text) != 0 || a.capacity() < 16) fails |= 1;
    big.assign(text, text + 10);
    if (big.size() != 10 || memcmp(big.c_str(), text, 10) != 0 || big.c_str()[10] != 0 || big.c_str() != block) fails |= 2;
    printf(fails ? "00567d60_TEST FAIL %d\n" : "00567d60_TEST PASS\n", fails);
    return fails;
}
