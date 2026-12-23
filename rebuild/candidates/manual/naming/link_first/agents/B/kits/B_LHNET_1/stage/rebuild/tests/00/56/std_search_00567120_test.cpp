// Behaviour test for 0x00567120, on the row's own source: std::search with _Eq_traits: the first match in a character range; the end of the range without one.
#include "../src/compiled/00/56/std_search_00567120.cpp"
#include <string.h>
#include <stdio.h>

static int Find(const char* text, const char* needle)
{
    return (int)(std::search(text, text + strlen(text), needle, needle + strlen(needle), std::_Eq_traits<std::char_traits<char> >()) - text);
}

int main()
{
    int fails = 0;
    if (Find("hello world", "world") != 6 || Find("hello world", "o") != 4) fails |= 1;
    if (Find("hello world", "xyz") != 11 || Find("hello world", "") != 0 || Find("", "abc") != 0) fails |= 2;
    if (Find("aaab", "aab") != 1 || Find("abcab", "abd") != 5 || Find("ab", "abc") != 2) fails |= 4;
    printf(fails ? "00567120_TEST FAIL %d\n" : "00567120_TEST PASS\n", fails);
    return fails;
}
