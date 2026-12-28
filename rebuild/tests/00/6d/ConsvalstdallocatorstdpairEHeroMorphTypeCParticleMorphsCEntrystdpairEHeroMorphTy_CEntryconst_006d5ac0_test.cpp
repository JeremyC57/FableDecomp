// Behaviour test for 0x006D5AC0: CThingAICreature::InitCreaturePosition()
// It links the row's own object. Expected from the code of Fable.exe: the brain (pointer at +1A8) does it.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?InitCreaturePosition@CThingAICreature@@QAEXXZ")
extern "C" void __fastcall Init(void* p) { Say("brain", p); }
#pragma comment(linker, "/alternatename:?InitCreaturePosition@CAIBrain@@QAEXXZ=@Init@4")
int main()
{
    g_on = true;
    memset(g_object, 0xAB, sizeof g_object); At<void*>(g_object, 0x1A8) = g_object + 0x300; Function(g_object); EXPECT("brain@300 ");
    g_on = false;
    printf(g_fails ? "006d5ac0_TEST FAIL\n" : "PASS_006d5ac0\n");
    return g_fails ? 1 : 0;
}
