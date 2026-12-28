// Behaviour test for 0x00403510: CSystemManagerInit::~CSystemManagerInit()
// It links the row's own object. Expected from the code of Fable.exe: the members are destroyed last to first at +BC, +B8, +94, +30, +2C, +C; nothing else is written.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??1CSystemManagerInit@@QAE@XZ")
extern "C" void __fastcall DestroyWide(void* p) { Say("wide", p); }
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DestroyWide@4")
extern "C" void __fastcall DestroyString(void* p) { Say("string", p); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DestroyString@4")
int main()
{
    g_on = true;
    memset(g_object, 0xAB, sizeof g_object); Function(g_object);
    EXPECT("wide@bc wide@b8 wide@94 string@30 string@2c wide@c ");
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(g_object[i] == (char)0xAB);
    g_on = false;
    printf(g_fails ? "00403510_TEST FAIL\n" : "FABLETLC_DESTVAL_CCONFLICT_00403510 PASS\n");
    return g_fails ? 1 : 0;
}
