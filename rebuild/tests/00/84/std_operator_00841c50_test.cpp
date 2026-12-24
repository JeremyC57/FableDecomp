// Behaviour test for 0x00841C50, on the row's own source: operator+(const char*, string) gives a new string of both texts.
#include "../src/compiled/00/84/std_operator_00841c50.cpp"
#include <stdio.h>

// the members are private: they are read at their retail offsets

int main()
{
    int fails = 0;
    std::string b("index.html"), none("");
    if (!("GET /" + b == "GET /index.html") || !("" + b == "index.html") || !("x" + none == "x")) fails |= 1;
    if (!(b == "index.html")) fails |= 2;
    printf(fails ? "00841c50_TEST FAIL %d\n" : "00841c50_TEST PASS\n", fails);
    return fails;
}
