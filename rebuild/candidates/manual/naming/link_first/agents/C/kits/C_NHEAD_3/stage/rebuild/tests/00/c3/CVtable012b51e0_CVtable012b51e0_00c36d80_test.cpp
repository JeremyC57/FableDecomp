// Behaviour test for 0x00C36D80: CGridFractionVisitor::CGridFractionVisitor(fraction)
// The class table (its slot 0 is Visit) and the pointer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCGridFractionVisitor@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCResourceWorldVisitor@@UAEPAXI@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, void* fraction);
#pragma comment(linker, "/alternatename:@Function@12=??0CGridFractionVisitor@@QAE@PAUCVector3@@@Z")
extern "C" void __fastcall Visit(void* self, void*, void* world) { CHECK(world == (void*)0x77); Log("visit"); }
#pragma comment(linker, "/alternatename:?Visit@CGridFractionVisitor@@UAEXPAUCResourceWorld@@@Z=@Visit@12")
static void CheckTable(void* object) { typedef void (__fastcall *TVisit)(void*, void*, void*); void** table = *(void***)object; CHECK(*(unsigned char*)table[0] == 0x55); ((TVisit)table[0])(object, 0, (void*)0x77); EXPECT("visit "); }
int main()
{
    static long object[3]; object[2] = 0x5A5A5A5A; int fraction; CHECK(Function(object, 0, &fraction) == object && object[1] == (long)&fraction && object[2] == 0x5A5A5A5A); CheckTable(object);
    printf(g_fails ? "00c36d80_TEST FAIL\n" : "00c36d80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
