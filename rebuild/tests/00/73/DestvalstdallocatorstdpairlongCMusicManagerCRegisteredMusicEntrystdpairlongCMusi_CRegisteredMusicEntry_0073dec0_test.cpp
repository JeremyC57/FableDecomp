// Behaviour test for 0x0073DEC0: std::_Destroy<CIcicleData>
// It links the row's own object. Expected from the code of Fable.exe: the members are destroyed last to first at +8, +0; nothing else is written.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??$_Destroy@VCIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@@std@@YIXPAVCIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@@Z")
extern "C" void __fastcall DestroyPointer(void* p) { Say("pointer", p); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DestroyPointer@4")
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    memset(g_object, 0xAB, sizeof g_object); Function(g_object);
    EXPECT("pointer@8 pointer@0 ");
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(g_object[i] == (char)0xAB);
    g_on = false;
    printf(g_fails ? "0073dec0_TEST FAIL\n" : "PASS_0073dec0\n");
    return g_fails ? 1 : 0;
}
