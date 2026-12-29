// Behaviour test for 0x00C70A60: sse2Memcpy128(to, from) -- copies 128 bytes
// Aligned buffers; the bytes before and behind keep their values, the source too.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __cdecl CFunction(void* to, const void* from);
#pragma comment(linker, "/alternatename:_CFunction=?sse2Memcpy128@@YAXPAXPBX@Z")
static char g_to[0x140], g_from[0x140];
int main()
{
    int i; char* to = (char*)(((unsigned long)g_to + 0x4F) & ~15); char* from = (char*)(((unsigned long)g_from + 0x4F) & ~15); memset(g_to, 0x5A, sizeof g_to); for (i = 0; i < 0x140; ++i) g_from[i] = (char)(i * 7 + 1);
    CFunction(to, from); for (char* p = g_to; p < g_to + sizeof g_to; ++p) CHECK(*p == (p >= to && p < to + 128 ? from[p - to] : 0x5A)); for (i = 0; i < 0x140; ++i) CHECK(g_from[i] == (char)(i * 7 + 1));
    printf(g_fails ? "00c70a60_TEST FAIL\n" : "00c70a60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
