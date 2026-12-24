// Behaviour test for 0x00569690, on the row's own source: operator+(string, string) gives a new string of both texts.
#include "../src/compiled/00/56/std_operator_00569690.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::string a("left "), b("right"), none("");
    if (!(a + b == "left right") || !(none + b == "right") || !(a + none == "left ") || (none + none).size() != 0) fails |= 1;
    if (!(a == "left ") || !(b == "right")) fails |= 2;
    printf(fails ? "00569690_TEST FAIL %d\n" : "00569690_TEST PASS\n", fails);
    return fails;
}
