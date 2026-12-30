// Behaviour test for 0x004D4033: CShopItem::CShopItem() -- price multiplier and restock period 1, the five others 0
// Every word of the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CShopItem@@QAE@XZ")
int main()
{
    char* const level = Here();
    long item[10]; float one = 1.0f; memset(item, 0x5A, sizeof item); CHECK((Dirty(), Function(item)) == item);
    for (int i = 0; i < 10; ++i) CHECK(item[i] == (i == 1 ? *(long*)&one : i == 3 ? 1 : i < 7 ? 0 : 0x5A5A5A5A));
    CHECK(Here() == level);
    printf(g_fails ? "004d4033_TEST FAIL\n" : "004d4033_TEST PASS\n");
    return g_fails ? 1 : 0;
}
