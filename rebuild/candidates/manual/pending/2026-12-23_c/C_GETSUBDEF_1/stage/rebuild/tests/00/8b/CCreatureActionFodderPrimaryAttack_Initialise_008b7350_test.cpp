// Behaviour test for 0x008B7350: CCreatureAction_FodderPrimaryAttack::Initialise() -- WASP_VS_WASP for a wasp whose living flying target is a wasp, else STRIKE_MEDIUM_FRONT
// Both creatures of each kind, the target missing, dead or on the ground.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Initialise@CCreatureAction_FodderPrimaryAttack@@UAEXXZ")
static char g_self[0x120], g_things[2][0xC0]; static char g_vt[4];
extern "C" void* __fastcall GetItem(const void* pointer) { CHECK(pointer == g_self + 8 || pointer == g_self + 0xA8); return At<void*>((void*)pointer, 4); }
extern "C" void __fastcall SetAnimation(void* self, void*, Text** name) { CHECK(self == g_self); Log((*name)->Chars); }
extern "C" void __fastcall BaseInitialise(void* self) { CHECK(self == g_self); Log("base"); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z=@SetAnimation@12")
#pragma comment(linker, "/alternatename:?Initialise@CCombatActionBase@@UAEXXZ=@BaseInitialise@4")
int main()
{
    static const long groups[] = { 0x100, 0, 0x101, 0x10000 }; At<void*>(g_self, 0xC) = g_things[0]; At<void*>(g_self, 0) = g_vt;
    for (int a = 0; a < 4; ++a) for (int b = 0; b < 4; ++b) for (int k = 0; k < 16; ++k) {
        int count = k & 1; bool target = (k & 2) != 0, dead = (k & 4) != 0, flies = (k & 8) != 0; SetLookup(true, count); for (int i = 0; i < 2; ++i) { At<void*>(g_things[i], 0x70) = g_base[i]; g_things[i][0x91] = 0x7E; g_things[i][0x6C] = (char)0xF7; } At<long>(g_def[0], 0xAC) = groups[a]; At<long>(g_def[1], 0xAC) = groups[b];
        At<void*>(g_self, 0xAC) = target ? g_things[1] : 0; if (dead) g_things[1][0x91] = 1; if (flies) g_things[1][0x6C] = 8; bool second = a == 0 && target && !dead && flies; char want[100]; sprintf(want, "%s ", second && b == 0 ? "WASP_VS_WASP" : "STRIKE_MEDIUM_FRONT");
        Function(g_self); char* s = g_log; CHECK(!strncmp(s, want, strlen(want))); CHECK((strstr(s, "def-gone ") != 0) == !count && (strstr(s, "def2-gone ") != 0) == (second && !count) && strstr(s, "base ") != 0); g_log[0] = 0; LOOKED(second ? 2 : 1, count); CHECK(At<long>(g_def[1], 4) == count);
    }
    printf(g_fails ? "008b7350_TEST FAIL\n" : "008b7350_TEST PASS\n");
    return g_fails ? 1 : 0;
}
