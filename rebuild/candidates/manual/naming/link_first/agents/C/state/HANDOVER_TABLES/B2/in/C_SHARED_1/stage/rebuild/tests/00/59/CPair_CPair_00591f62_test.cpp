// Behaviour test for 0x00591F62: std::pair<CCharString, CCharString>::~pair()
// It links the row's own object. Expected from the code of Fable.exe: the members are destroyed last to first at +4, +0; nothing else is written.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??1?$pair@VCCharString@@V1@@std@@QAE@XZ")
extern "C" void __fastcall DestroyString(void* p) { Say("string", p); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DestroyString@4")
int main()
{
    g_on = true;
    memset(g_object, 0xAB, sizeof g_object); Function(g_object);
    EXPECT("string@4 string@0 ");
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(g_object[i] == (char)0xAB);
    g_on = false;
    printf(g_fails ? "00591f62_TEST FAIL\n" : "PASS_00591f62\n");
    return g_fails ? 1 : 0;
}
