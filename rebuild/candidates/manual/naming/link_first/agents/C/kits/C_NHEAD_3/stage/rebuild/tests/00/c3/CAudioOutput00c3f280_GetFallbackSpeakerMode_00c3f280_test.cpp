// Behaviour test for 0x00C3F280: CSalPlatform::GetFallbackOutputConfig(config)
// All values from 0 to 256 and two large ones.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" int __fastcall Function(void* self, void*, unsigned int config);
#pragma comment(linker, "/alternatename:@Function@12=?GetFallbackOutputConfig@CSalPlatform@@AAE?AW4COUTPUTCONFIG@@W42@@Z")
int main()
{
    for (unsigned int config = 0; config <= 256; ++config) CHECK(Function(0, 0, config) == (config == 1 || config == 2 || config == 4 ? 0 : config == 8 ? 4 : config == 0x40 ? 8 : config == 0x80 ? 0x40 : 0x80));
    CHECK(Function(0, 0, 0xFFFFFFFF) == 0x80 && Function(0, 0, 0x80000001) == 0x80);
    printf(g_fails ? "00c3f280_TEST FAIL\n" : "00c3f280_TEST PASS\n");
    return g_fails ? 1 : 0;
}
