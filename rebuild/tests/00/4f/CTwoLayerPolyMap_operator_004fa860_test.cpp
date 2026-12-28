// Behaviour test for 0x004FA860: CFileFormatMapHeader::ConvertFromOld(old) -- takes over the fields of the version before; the checksum becomes 0
// Every byte of the 67618 of the header: the five of its base stay, the fields come from the old header, and the old header is not changed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* header, void* edx, const void* old);
#pragma comment(linker, "/alternatename:@Function@12=?ConvertFromOld@CFileFormatMapHeader@@QAEXPBVCOldFileFormatMapHeader8@@@Z")
static unsigned char g_header[67618 + 16], g_old[sizeof g_header], g_want[sizeof g_header], g_was[sizeof g_header];
int main()
{
    for (int seed = 1; seed < 4; ++seed) {
        for (int i = 0; i < (int)sizeof g_old; ++i) g_was[i] = g_old[i] = (unsigned char)(i * 7 + (i >> 8) * 3 + seed * 31);
        memset(g_header, 0xA5, sizeof g_header); memset(g_want, 0xA5, sizeof g_want); memcpy(g_want + 5, g_old + 5, 0x1081E - 5); At<long>(g_want, 0x1081E) = 0;
        Function(g_header, 0, g_old); CHECK(!memcmp(g_want, g_header, sizeof g_want)); CHECK(!memcmp(g_was, g_old, sizeof g_was));
    }
    printf(g_fails ? "004fa860_TEST FAIL\n" : "004fa860_TEST PASS\n");
    return g_fails ? 1 : 0;
}
