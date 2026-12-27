// Behaviour test for 0x007A6BE0: NTCMessages::CMessageOnMeshReplaced's deleting destructor -- the destructor, then the memory when bit 0 of the flags is set
// It links the row's own object. Expected from the code of Fable.exe: the destructor for the same object; then operator delete for it when bit 0 of the flags is set, whatever the other bits are; the object as result.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024]; static char g_object[0x300], g_thing[0x100], g_graphic[0x80];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* object, void* edx, unsigned int flags);
extern "C" void __fastcall Destructor0(void* object) { Log("destructor0", object); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@Destructor0@4")
void operator delete(void* memory) { Log("delete", memory); }
#pragma comment(linker, "/alternatename:@Function@12=??_GCMessageOnMeshReplaced@NTCMessages@@UAEPAXI@Z")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CMessageBase@NTCMessages@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CMessageOnMeshReplaced@NTCMessages@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?SendMessageW@CThing@@QAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetAsChanged@CTCGraphicAppearance@NGraphicAppearance@@QAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPhysicsMeshInfoFromGraphic@CTCPhysicsBase@@QAEXABVCEngineGraphic@@@Z=_Unused")
int main()
{
    for (unsigned int flags = 0; flags < 8; ++flags) { CHECK(Function(g_object, 0, flags) == g_object); EXPECT((flags & 1) ? "destructor0+0 delete+0 " : "destructor0+0 "); }
    printf(g_fails ? "007a6be0_TEST FAIL\n" : "PASS_007a6be0\n");
    return g_fails ? 1 : 0;
}
