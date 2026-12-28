// Behaviour test for 0x00A66B10: CMouse::EmptyEventStore() -- no stored events any more
// The count at +0x3404 becomes 0; the events themselves stay.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* mouse);
#pragma comment(linker, "/alternatename:@Function@4=?EmptyEventStore@CMouse@@IAEXXZ")
static char g_mouse[0x3500];
int main()
{
    for (int count = -1; count < 300; count += 50) { memset(g_mouse, 0x5A, sizeof g_mouse); At<long>(g_mouse, 0x3404) = count; Function(g_mouse); CHECK(At<long>(g_mouse, 0x3404) == 0); for (int i = 0; i < (int)sizeof g_mouse; ++i) CHECK(i / 4 == 0x3404 / 4 || g_mouse[i] == 0x5A); }
    printf(g_fails ? "00a66b10_TEST FAIL\n" : "OK_00a66b10\n");
    return g_fails ? 1 : 0;
}
