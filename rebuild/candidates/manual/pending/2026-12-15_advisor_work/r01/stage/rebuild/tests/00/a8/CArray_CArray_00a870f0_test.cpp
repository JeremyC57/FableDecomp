// Behaviour test for 00a870f0: CArray<unsigned short>'s copy constructor (engine/CArray.h, the user-written forwarder) gives an independent
// array with the same elements; an empty array copies to an empty one.
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#include "engine/CArray.h"
#include <cstdio>
int main()
{
    CArray<unsigned short> a;
    a.push_back(7); a.push_back(400); a.push_back(65535);
    CArray<unsigned short> b(a);
    int ok = b.size() == 3 && b[0] == 7 && b[1] == 400 && b[2] == 65535 && &b[0] != &a[0];
    a[0] = 1;
    ok = ok && b[0] == 7;
    CArray<unsigned short> e;
    CArray<unsigned short> c(e);
    ok = ok && c.size() == 0;
    if (!ok) { std::printf("00a870f0_TEST FAIL\n"); return 1; }
    std::printf("00a870f0_TEST PASS\n");
    return 0;
}
