// Behaviour test for 0x00749DC0: CTCCreatureGenerator::AreAllCreaturesAlive() const -- always false
// Whatever stands in the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?AreAllCreaturesAlive@CTCCreatureGenerator@@QBE_NXZ")
int main()
{
    static unsigned char object[0x100]; for (int fill = 0; fill < 256; fill += 51) { memset(object, fill, sizeof object); CHECK(!Function(object)); for (int i = 0; i < 0x100; ++i) CHECK(object[i] == fill); }
    printf(g_fails ? "00749dc0_TEST FAIL\n" : "AUTO_TINY_00749dc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
