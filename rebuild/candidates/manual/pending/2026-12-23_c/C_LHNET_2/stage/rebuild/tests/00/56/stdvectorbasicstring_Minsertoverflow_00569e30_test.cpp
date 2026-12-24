// Behaviour test for 0x00569E30, on the row's own source: vector<string>::_M_insert_overflow, reached through push_back: a full vector moves its strings into a block of twice the size.
#include "../src/compiled/00/56/stdvectorbasicstring_Minsertoverflow_00569e30.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::vector<std::string> v; char t[3] = "a0";
    for (int i = 0; i < 9; ++i) { t[1] = (char)('0' + i); v.push_back(std::string(t)); }
    if (v.size() != 9) fails |= 1;
    for (int k = 0; k < 9; ++k) if (v[k].size() != 2 || v[k].c_str()[1] != '0' + k) fails |= 2;
    printf(fails ? "00569e30_TEST FAIL %d\n" : "00569e30_TEST PASS\n", fails);
    return fails;
}
