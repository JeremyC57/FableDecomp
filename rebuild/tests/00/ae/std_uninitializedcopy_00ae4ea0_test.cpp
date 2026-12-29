// Test for 0x00AE4EA0 std::__uninitialized_copy of a 12-byte record: the function under test comes from the object of its row, here it is only declared.
#include <stdio.h>
#include <string.h>
class CUnprovenRecord_00ae6c70 { public: unsigned long Word0, Word1, Word2; };
namespace std {
struct __false_type { };
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&);     // the row
}
int main()
{
    CUnprovenRecord_00ae6c70 from[4], to[5], was[5];
    for (int i = 0; i < 4; ++i) { from[i].Word0 = 10 * i + 1; from[i].Word1 = 10 * i + 2; from[i].Word2 = 10 * i + 3; }
    memset(to, 0xcc, sizeof to); memset(was, 0xcc, sizeof was);
    CUnprovenRecord_00ae6c70* none = std::__uninitialized_copy(&from[1], &from[1], &to[1], std::__false_type());
    bool ok = none == &to[1] && memcmp(to, was, sizeof to) == 0;            // an empty range
    CUnprovenRecord_00ae6c70* end = std::__uninitialized_copy(&from[1], &from[4], &to[1], std::__false_type());
    ok = ok && end == &to[4] && memcmp(&to[1], &from[1], 3 * sizeof from[0]) == 0;
    ok = ok && memcmp(&to[0], &was[0], sizeof to[0]) == 0 && memcmp(&to[4], &was[4], sizeof to[0]) == 0 && from[1].Word0 == 11 && from[3].Word2 == 33;
    if (!ok) { puts("00ae4ea0_TEST FAIL"); return 1; }
    puts("00ae4ea0_TEST PASS");
    return 0;
}
