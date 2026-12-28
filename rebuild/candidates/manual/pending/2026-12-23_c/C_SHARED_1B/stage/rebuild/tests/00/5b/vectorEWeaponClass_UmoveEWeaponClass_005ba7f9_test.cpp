// Behaviour test for 0x005BA7F9: std::find over EClothingSuitPart pointers
// It links the row's own object. Expected from the code of Fable.exe: the first element with the value, else last, for every length up to 11.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" int* __fastcall Function(int* first, int* last, const int* value);
#pragma comment(linker, "/alternatename:@Function@12=??$find@PAW4EClothingSuitPart@@W41@@std@@YIPAW4EClothingSuitPart@@PAW41@0ABW41@@Z")
int main()
{
    g_on = true;
    int part[12]; int i; for (i = 0; i < 12; ++i) part[i] = 100 + i;
    for (int n = 0; n < 12; ++n) for (int v = 98; v < 114; ++v) CHECK(Function(part, part + n, &v) == part + (v >= 100 && v < 100 + n ? v - 100 : n));
    part[7] = 103; int v = 103; CHECK(Function(part, part + 12, &v) == part + 3); CHECK(Function(part + 4, part + 12, &v) == part + 7);
    g_on = false;
    printf(g_fails ? "005ba7f9_TEST FAIL\n" : "PASS_005ba7f9\n");
    return g_fails ? 1 : 0;
}
