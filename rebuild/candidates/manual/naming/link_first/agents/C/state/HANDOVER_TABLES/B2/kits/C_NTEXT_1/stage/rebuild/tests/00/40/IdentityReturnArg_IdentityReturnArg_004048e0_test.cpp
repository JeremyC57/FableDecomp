// Behaviour test for 0x004048E0: CRGBColour::CRGBColour() -- returns the colour and leaves its four bytes as they are
// Two objects with different bytes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CRGBColour@@QAE@XZ")
int main()
{
    char* const level = Here();
    unsigned char colour[2][8]; int i; for (i = 0; i < 16; ++i) colour[0][i] = (unsigned char)(i * 11 + 3);
    CHECK((Dirty(), Function(colour[0])) == colour[0] && (Dirty(), Function(colour[1])) == colour[1]); for (i = 0; i < 16; ++i) CHECK(colour[0][i] == (unsigned char)(i * 11 + 3));
    CHECK(Here() == level);
    printf(g_fails ? "004048e0_TEST FAIL\n" : "OK_004048e0\n");
    return g_fails ? 1 : 0;
}
