// Behaviour test for 0x00755C60: std::_Construct<pair<const CCharString, pair<long, long> > >
// It links the row's own object. Expected from the code of Fable.exe: at a place the string is copied by its constructor and the two words after it are copied; at 0 nothing happens.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* place, const void* value);
#pragma comment(linker, "/alternatename:@Function@8=??$_Construct@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@0@ABU10@@Z")
extern "C" void* __fastcall Copy(void* string, void*, const void* other) { Say("copy", string); Say("of", (void*)other); At<long>(string, 0) = 0x31; return string; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Copy@12")
int main()
{
    g_on = true;
    At<long>(g_object, 0x40) = 1; At<long>(g_object, 0x44) = 22; At<long>(g_object, 0x48) = 333; At<long>(g_object, 0x4C) = 4444;
    Function(g_object + 0x80, g_object + 0x40); EXPECT("copy@80 of@40 "); CHECK(At<long>(g_object, 0x80) == 0x31 && At<long>(g_object, 0x84) == 22 && At<long>(g_object, 0x88) == 333 && !At<long>(g_object, 0x8C) && !At<long>(g_object, 0x7C));
    Function(0, g_object + 0x40); EXPECT(""); CHECK(At<long>(g_object, 0x40) == 1 && At<long>(g_object, 0x44) == 22 && At<long>(g_object, 0x48) == 333);
    g_on = false;
    printf(g_fails ? "00755c60_TEST FAIL\n" : "PASS_00755c60\n");
    return g_fails ? 1 : 0;
}
