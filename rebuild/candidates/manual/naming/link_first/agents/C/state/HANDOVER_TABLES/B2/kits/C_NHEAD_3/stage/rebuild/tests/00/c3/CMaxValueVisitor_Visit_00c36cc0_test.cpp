// Behaviour test for 0x00C36CC0: CMaxValueVisitor::Visit(world)
// Smaller, equal and larger values.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* self, void*, void* world);
#pragma comment(linker, "/alternatename:@Function@12=?Visit@CMaxValueVisitor@@UAEXPAUCResourceWorld@@@Z")
static int g_world; static float g_value;
extern "C" float __fastcall Value(void* self) { CHECK(self == &g_world); return g_value; }
#pragma comment(linker, "/alternatename:?M@C00c361e0@@QAEMXZ=@Value@4")
int main()
{
    static float visitor[2] = { 0.0f, 2.0f }; g_value = 1.0f; Function(visitor, 0, &g_world); CHECK(visitor[1] == 2.0f); g_value = 2.0f; Function(visitor, 0, &g_world); CHECK(visitor[1] == 2.0f); g_value = 2.5f; Function(visitor, 0, &g_world); CHECK(visitor[1] == 2.5f && visitor[0] == 0.0f);
    printf(g_fails ? "00c36cc0_TEST FAIL\n" : "00c36cc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
