// Behaviour test for 0x00C37400: CGridFractionVisitor::~CGridFractionVisitor()
// Only the class table changes: the object is a plain CResourceWorldVisitor again, whose slot 0 is not the Visit of the class any more and whose slot 1 frees it.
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
#pragma comment(linker, "/alternatename:?Visit@CGridFractionVisitor@@UAEXPAUCResourceWorld@@@Z=_Unused")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CGridFractionVisitor@@UAE@XZ")
static long g_object[2] = { 0x5A5A5A5A, 0x1234 };
void __cdecl operator delete(void* block) throw() { CHECK(block == g_object); Log("free"); }
int main()
{
    Function(g_object); CHECK(g_object[1] == 0x1234 && g_object[0] != 0x5A5A5A5A); CHECK((*(void***)g_object)[0] != (void*)Unused); typedef void* (__fastcall *TDelete)(void*, void*, unsigned int); long table = g_object[0]; CHECK(((TDelete)(*(void***)g_object)[1])(g_object, 0, 1) == g_object); EXPECT("free "); CHECK(g_object[0] == table);
    printf(g_fails ? "00c37400_TEST FAIL\n" : "PASS_00c37400\n");
    return g_fails ? 1 : 0;
}
