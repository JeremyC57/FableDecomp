// Behaviour test for 0x00406800: CUserProfileManager::OnPostDeviceReset() -- always true
// Whatever stands in the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" int __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnPostDeviceReset@CUserProfileManager@@MAE_NXZ")
int main()
{
    char* const level = Here();
    unsigned char object[0x40]; for (int fill = 0; fill < 256; fill += 51) { memset(object, fill, sizeof object); CHECK((unsigned char)(Dirty(), Function(object)) == 1); for (int i = 0; i < 0x40; ++i) CHECK(object[i] == fill); }
    CHECK(Here() == level);
    printf(g_fails ? "00406800_TEST FAIL\n" : "00406800_TEST PASS\n");
    return g_fails ? 1 : 0;
}
