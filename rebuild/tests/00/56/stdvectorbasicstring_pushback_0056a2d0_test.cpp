// Behaviour test for 0x0056A2D0, on the row's own source: vector<string>::push_back copies the string to the end, with and without room.
#include "../src/compiled/00/56/stdvectorbasicstring_pushback_0056a2d0.cpp"
#include <stdio.h>

int main()
{
    int fails = 0;
    std::vector<std::string> v; std::string s("first");
    v.push_back(s); s = "second"; v.push_back(s); s = "third"; v.push_back(s); const std::string* block = &v[0];
    v.push_back(std::string("fourth"));                     // capacity is 4 now: no move
    if (v.size() != 4 || &v[0] != block || !(v[0] == "first") || !(v[1] == "second") || !(v[2] == "third") || !(v[3] == "fourth")) fails |= 1;
    if (v[2].c_str() == s.c_str()) fails |= 2;
    printf(fails ? "0056a2d0_TEST FAIL %d\n" : "0056a2d0_TEST PASS\n", fails);
    return fails;
}
