// Behaviour test for 0x0088B7A0: CAIBrain::SuspendableProcess()
// It links the row's own object. Expected from the code of Fable.exe: unless the active state group (+38) has terminated (+10 of the group), it is updated, with the flag at +8D set around the call.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?SuspendableProcess@CAIBrain@@EAEXXZ")
extern "C" void __fastcall UpdateMain(void* group) { Say("update", group); CHECK(At<bool>(g_object, 0x8D)); }
#pragma comment(linker, "/alternatename:?UpdateMain@CAIStateGroupBase@@QAEXXZ=@UpdateMain@4")
int main()
{
    g_on = true;
    for (int ended = 0; ended < 2; ++ended) for (int flag = 0; flag < 2; ++flag) {
        memset(g_object, 0, sizeof g_object); At<void*>(g_object, 0x38) = g_object + 0x100; At<bool>(g_object, 0x110) = ended != 0; At<bool>(g_object, 0x8D) = flag != 0;
        Function(g_object); EXPECT(ended ? "" : "update@100 "); CHECK(At<bool>(g_object, 0x8D) == (ended && flag)); CHECK(!At<char>(g_object, 0x8C) && !At<char>(g_object, 0x8E));
    }
    g_on = false;
    printf(g_fails ? "0088b7a0_TEST FAIL\n" : "0088b7a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
