// Behaviour test for 0x00841B70, on the row's own source: operator+(string, const char*) gives a new string of both texts.
#include "../src/compiled/00/84/std_operator_00841b70.cpp"
#include <stdio.h>

// the members are private: they are read at their retail offsets

int main()
{
    int fails = 0;
    std::string a("Host: "), none("");
    if (!(a + "www.example.net" == "Host: www.example.net") || !(a + "" == "Host: ") || !(none + "x" == "x")) fails |= 1;
    if (!(a == "Host: ")) fails |= 2;
    printf(fails ? "00841b70_TEST FAIL %d\n" : "00841b70_TEST PASS\n", fails);
    return fails;
}
