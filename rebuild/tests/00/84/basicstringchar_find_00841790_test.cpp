// Behaviour test for 0x00841790, on the row's own source: basic_string<char>::find(const char*, pos): the first place at or after pos, npos without one.
#include "../src/compiled/00/84/basicstringchar_find_00841790.cpp"
#include "stlport/fable_string_bodies.h"
#include <stdio.h>

int main()
{
    int fails = 0;
    const std::string text("http://host:8080/path");
    if (text.find("://", 0) != 4 || text.find(":", 5) != 11 || text.find("/", 7) != 16 || text.find("http", 0) != 0) fails |= 1;
    if (text.find("zzz", 0) != std::string::npos || text.find("path", 18) != std::string::npos || text.find("", 3) != 3) fails |= 2;
    printf(fails ? "00841790_TEST FAIL %d\n" : "00841790_TEST PASS\n", fails);
    return fails;
}
