// Behaviour test for 0x005B157D: the deleting destructor of std::pair<CComponent* const, std::pair<CWideString, long> >
// It links the row's own object. Expected from the code of Fable.exe: the destructor runs once on the part at +4; the memory is given back only when bit 0 of the flags is set; the object is returned.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* object, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_G?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@QAEPAXI@Z")
extern "C" void __fastcall Destroy(void* p) { Say("wide", p); }
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@Destroy@4")
void __cdecl operator delete(void* p) { Say("delete", p); }
int main()
{
    g_on = true;
    for (unsigned int flags = 0; flags < 6; ++flags) { CHECK(Function(g_object, 0, flags) == g_object); EXPECT((flags & 1) ? "wide@4 delete@0 " : "wide@4 "); }
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(!g_object[i]);
    g_on = false;
    printf(g_fails ? "005b157d_TEST FAIL\n" : "PASS_005b157d\n");
    return g_fails ? 1 : 0;
}
