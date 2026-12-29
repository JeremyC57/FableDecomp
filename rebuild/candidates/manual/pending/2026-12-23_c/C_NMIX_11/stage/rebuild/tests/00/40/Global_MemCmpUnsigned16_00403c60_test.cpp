// Behaviour test for 0x00403C60: std::__char_traits_base<wchar_t, wint_t>::compare(s1, s2, n)
// Equal runs, a difference at each place in both directions, units above 0x7FFF and above 0xFF, a difference behind the count, no units at all; a zero does not end the run.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" int __cdecl CFunction(const unsigned short* a, const unsigned short* b, unsigned int n);
#pragma comment(linker, "/alternatename:_CFunction=?compare@?$__char_traits_base@GG@std@@SAHPBG0I@Z")
int main()
{
    unsigned short a[6] = { 'a', 0, 0x1234, 0xFFFE, 7, 9 }, b[6]; int i, n; memcpy(b, a, sizeof a);
    for (n = 0; n <= 6; ++n) { CHECK(CFunction(a, b, n) == 0); for (i = 0; i < 6; ++i) { b[i] = (unsigned short)(a[i] + 1); CHECK(CFunction(a, b, n) == (i < n ? -1 : 0)); CHECK(CFunction(b, a, n) == (i < n ? 1 : 0)); b[i] = (unsigned short)(a[i] ^ 0x8000); CHECK(CFunction(a, b, n) == (i < n ? (a[i] < 0x8000 ? -1 : 1) : 0)); b[i] = a[i]; } }
    b[1] = 5; b[2] = 0; CHECK(CFunction(a, b, 6) == -1 && CFunction(b, a, 6) == 1);
    printf(g_fails ? "00403c60_TEST FAIL\n" : "MEMCMP_UNSIGNED16_TEST PASS\n");
    return g_fails ? 1 : 0;
}
