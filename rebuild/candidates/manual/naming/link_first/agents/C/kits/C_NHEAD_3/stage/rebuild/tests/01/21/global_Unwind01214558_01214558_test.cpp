// Behaviour test for 0x01214558: the unwind function 0x01214558 of CGridCursor::PostFraction 0x00C36FB0
// Run through its parent: slot 10 of the items throws.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCGridFractionVisitor@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCResourceWorldVisitor@@UAEPAXI@Z=_Unused")
extern "C" void __fastcall Function(void* self, void*, void* fraction);
#pragma comment(linker, "/alternatename:@Function@12=?PostFraction@CGridCursor@@QAEXPAUCVector3@@@Z")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
extern "C" void __fastcall Visit(void* self, void*, void* world) { CHECK(world == (void*)0x77); Log("visit"); }
#pragma comment(linker, "/alternatename:?Visit@CGridFractionVisitor@@UAEXPAUCResourceWorld@@@Z=@Visit@12")
static void CheckTable(void* object) { typedef void (__fastcall *TVisit)(void*, void*, void*); void** table = *(void***)object; CHECK(*(unsigned char*)table[0] == 0x55); ((TVisit)table[0])(object, 0, (void*)0x77); EXPECT("visit "); }
static char g_cursor[0x50]; static int g_throw; static char g_fraction[12];
extern "C" void __fastcall Each(void* self, void*, void* visitor)
{
    CHECK(self == g_cursor + 0x10); CheckTable(visitor); Log("each"); CHECK(At<void*>(visitor, 4) == g_fraction);
    if (g_throw) throw 5;
}
int main()
{
    At<void*>(g_cursor, 0x10) = TableWith(10, (void*)Each); Function(g_cursor, 0, g_fraction); EXPECT("each ");
    g_throw = 1; int caught = 0; try { Function(g_cursor, 0, g_fraction); } catch (int value) { caught = value; } CHECK(caught == 5); EXPECT("each ");       // the unwind function runs the destructor of the visitor
    printf(g_fails ? "01214558_TEST FAIL\n" : "01214558_TEST PASS\n");
    return g_fails ? 1 : 0;
}
