// Behaviour test for 0x005693B0, on the row's own source: basic_string<char>::assign(first, last): shorter text stays in the block, longer text appends the rest.
#include "../src/compiled/00/56/stdbasicstring_assign_005693b0.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    const char* text = "0123456789abcdefghijklmnopqrstuvwxyz";
    std::string s("abcdef"); const char* block = s.c_str();
    std::string& r = s.assign(text, text + 3);
    if (&r != &s || !(s == "012") || s.c_str() != block) fails |= 1;
    s.assign(text, text + 36);
    if (s.size() != 36 || strcmp(s.c_str(), text) != 0) fails |= 2;
    s.assign(text, text);
    if (s.size() != 0 || s.c_str()[0] != 0) fails |= 4;
    printf(fails ? "005693b0_TEST FAIL %d\n" : "005693b0_TEST PASS\n", fails);
    return fails;
}
