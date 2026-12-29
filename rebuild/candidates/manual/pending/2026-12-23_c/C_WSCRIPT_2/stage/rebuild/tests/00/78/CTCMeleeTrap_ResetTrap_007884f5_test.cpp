// Behaviour test for 0x007884F5: CTCMeleeTrap::ResetTrap()
// The row's source is included, because the name of STrapReset holds the path of the file (unnamed namespace): the flag, the reset animation and the reference on the appearance definition.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "007884f5.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCAnimFilterBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCAnimFilterNoGroup@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterNoGroup@@UBEPAVCAnimFilterBase@@XZ=_Unused")
namespace { CCharString STrapReset("TRAP_RESET"); }
struct SBase { void** VTable; char Pad[0x18]; void* Manager; }; struct SAppearance { void** VTable; long Count; char Pad[0x2C]; char Animation[16]; };         // definition manager +0x1C; CAppearanceDef::Animation +0x34
static SBase g_base; static SAppearance g_appearance; static void* g_baseTable[20]; static void* g_defTable[20]; static char g_manager, g_thing[0x80]; static char g_trap[0x80]; static long g_index = 321; static bool g_exists;
extern "C" const char** __fastcall NameCtor(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; return self; }
extern "C" void __fastcall NameDtor(const char** self) { *self = 0; }
extern "C" void __fastcall Unexpected() { printf("unexpected call\n"); exit(1); }
extern "C" long* __fastcall FindSubDef(void* self, int, const char** name) { CHECK(self == &g_base && !strcmp(*name, "CAppearanceDef") && g_trap[0x60] == 0); return &g_index; }
extern "C" SAppearance** __fastcall GetDefinition(void* self, int, SAppearance** result, long index) { CHECK(self == &g_manager && index == 321); ++g_appearance.Count; *result = &g_appearance; return result; }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == &g_appearance && g_appearance.Count == 0); Log("destroy"); }
extern "C" unsigned long __fastcall Exists(void* self, int, const char** name, void*** filter)
{
    CHECK(self == g_appearance.Animation && name == (const char**)&STrapReset && !strcmp(*name, "TRAP_RESET") && g_appearance.Count > 0); CHECK(((unsigned long (__fastcall*)(void*, int, void*))(*filter)[0])(filter, 0, 0) == 99); Log("exists?"); return g_exists ? 0xFFFFFF01 : 0xFFFFFF00;
}
extern "C" unsigned long __fastcall AnyGroup(void*, int, void*) { return 99; }                                                                  // CAnimFilterNoGroup::operator()
extern "C" void __fastcall StartAnimation(void* self, int, const char** name, unsigned long loop) { CHECK(self == g_trap && name == (const char**)&STrapReset && (unsigned char)loop == 0); Log("start"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NameCtor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@NameDtor@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")
#pragma comment(linker, "/alternatename:?AnimExists@CAnimationSet@@QBE_NABVCCharString@@ABVCAnimFilterBase@@@Z=@Exists@16")
#pragma comment(linker, "/alternatename:??RCAnimFilterNoGroup@@UBE_NABVCAnimationEntry@@@Z=@AnyGroup@12")
#pragma comment(linker, "/alternatename:?InitialiseAnimation@CTCMeleeTrap@@AAEXABVCCharString@@_N@Z=@StartAnimation@16")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ResetTrap@CTCMeleeTrap@@MAEXXZ")
static void Run(bool exists, long others, const char* log)
{
    int i; memset(g_trap, 0x5A, sizeof(g_trap)); At<void*>(g_trap, 4) = g_thing; g_exists = exists; g_appearance.Count = others; Function(g_trap); EXPECT(log);
    CHECK(g_appearance.Count == others); for (i = 0; i < 0x80; ++i) CHECK(i >= 4 && i < 8 || g_trap[i] == (i == 0x60 ? 0 : 0x5A));
}
int main()
{
    for (int i = 0; i < 20; ++i) g_baseTable[i] = g_defTable[i] = (void*)Unexpected; g_baseTable[14] = (void*)FindSubDef; g_defTable[1] = (void*)Destroy;
    g_base.VTable = g_baseTable; g_base.Manager = &g_manager; g_appearance.VTable = g_defTable; At<void*>(g_thing, 0x70) = &g_base;
    Run(false, 3, "exists? "); Run(true, 3, "exists? start "); Run(true, 0, "exists? start destroy "); Run(false, 0, "exists? destroy ");       // the last reference destroys the definition
    printf(g_fails ? "007884f5_TEST FAIL\n" : "007884f5_TEST PASS\n");
    return g_fails ? 1 : 0;
}
