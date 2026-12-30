// Behaviour test for 0x00445BC0: CGamePlayerInterface::IsRequireAttackButtonHeldForFlourish() const -- the flag at +0x4D of the controls definition (+0x7A0)
// Only that byte counts.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsRequireAttackButtonHeldForFlourish@CGamePlayerInterface@@QBE_NXZ")
static unsigned char g_interface[0x800], g_def[0x80];
int main()
{
    char* const level = Here();
    memset(g_interface, 0x5A, sizeof g_interface); At<void*>(g_interface, 0x7A0) = g_def;
    for (int other = 0; other < 2; ++other) for (int flag = 0; flag < 2; ++flag) { memset(g_def, other, sizeof g_def); g_def[0x4D] = (unsigned char)flag; CHECK((Dirty(), Function(g_interface)) == (flag != 0)); }
    CHECK(Here() == level);
    printf(g_fails ? "00445bc0_TEST FAIL\n" : "00445bc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
