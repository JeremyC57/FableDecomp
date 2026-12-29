// Behaviour test for 0x00C36CB0: CGridFractionVisitor::Visit(world)
// The place gets the coordinates that the visitor carries.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Function(void* self, void*, void* world);
#pragma comment(linker, "/alternatename:@Function@12=?Visit@CGridFractionVisitor@@UAEXPAUCResourceWorld@@@Z")
static int g_world; static float g_fraction[3];
extern "C" void __fastcall Level(void* self, void*, const void* fraction) { CHECK(self == &g_world && fraction == g_fraction); Log("level"); }
#pragma comment(linker, "/alternatename:?UpdateLevel@CAmbientZone@@QAEXABVC3DVector@@@Z=@Level@12")
int main()
{
    void* visitor[2] = { 0, g_fraction }; Function(visitor, 0, &g_world); EXPECT("level ");
    printf(g_fails ? "00c36cb0_TEST FAIL\n" : "00c36cb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
