// Behaviour test for 0x008FCF30: CAIStateGroupBase::UpdateMain()
// It links the row's own object. Expected from the code of Fable.exe: the function in slot 12 of the class table runs on the same object, no other one.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateMain@CAIStateGroupBase@@QAEXXZ")
static void __fastcall Update(void* group) { Say("update", group); }
static void __fastcall Wrong(void*) { CHECK(false); }
int main()
{
    g_on = true;
    void* table[20]; for (int i = 0; i < 20; ++i) table[i] = (void*)Wrong; table[12] = (void*)Update; At<void*>(g_object, 0x20) = table; Function(g_object + 0x20); EXPECT("update@20 ");
    g_on = false;
    printf(g_fails ? "008fcf30_TEST FAIL\n" : "PASS_008fcf30\n");
    return g_fails ? 1 : 0;
}
