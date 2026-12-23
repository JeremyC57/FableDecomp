// Behaviour test for 0x00777DB0, on the row's own source: basic_string<char>::reserve moves the characters into a block of max(res_arg, size()) + 1 bytes and never shrinks the text.
#include "../src/compiled/00/77/stdbasicstringchar_reserve_00777db0.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::string text("abc");
    text.reserve(40);
    if (text.capacity() < 40 || !(text == "abc") || text.c_str()[3] != 0) fails |= 1;
    const char* block = text.c_str();
    text.reserve(1);                                        // smaller than the text: still a new block, room for the text
    if (text.capacity() != 3 || !(text == "abc") || text.c_str() == block) fails |= 2;
    printf(fails ? "00777db0_TEST FAIL %d\n" : "00777db0_TEST PASS\n", fails);
    return fails;
}
