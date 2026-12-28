// Behaviour test for 0x007079E0: CTCHeroAttachableAppearanceModifiers::OnCreate() -- the modifiers of the creature definition unless they came with a save, then the horns, then the graphics are brought up to date
// 0 to 3 modifiers, loaded or not, with and without a creature definition; the other bits of the flag byte stay.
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
#pragma comment(linker, "/alternatename:@Function@4=?OnCreate@CTCHeroAttachableAppearanceModifiers@@UAEXXZ")
static char g_self[0x20], g_thing[0x80], g_graphic[4], g_defs[4], g_world[4]; static long g_list[3] = { 21, 22, 23 };
extern "C" void __fastcall AddModifier(void* self, void*, long index) { CHECK(self == g_self); char b[20]; sprintf(b, "add%ld", index); Log(b); }
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_defs; }
extern "C" long __fastcall GetIndex(void* manager, void*, Text** name) { CHECK(manager == g_defs && !strcmp((*name)->Chars, "OBJECT_HERO_HORNS")); return 99; }
extern "C" void __fastcall HiddenModifiers(void* self) { CHECK(self == g_self && !(g_self[0x14] & 1)); Log("modifiers"); }
extern "C" void __fastcall HiddenMaterials(void* self) { CHECK(self == g_self); Log("materials"); }
extern "C" void __fastcall Graphics(void* self) { CHECK(self == g_self); Log("graphics"); }
extern "C" void __fastcall SetChanged(void* graphic, void*, unsigned long flags) { CHECK(graphic == g_graphic && flags == 15); Log("changed"); }
extern "C" void* __fastcall PeekWorld(const void* self) { CHECK(self == g_self); return g_world; }
extern "C" long __fastcall GetFrame() { return 123456; }
#pragma comment(linker, "/alternatename:?AddAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@AddModifier@12")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@GetIndex@12")
#pragma comment(linker, "/alternatename:?UpdateHiddenModifiers@CTCHeroAttachableAppearanceModifiers@@AAEXXZ=@HiddenModifiers@4")
#pragma comment(linker, "/alternatename:?UpdateHiddenMaterials@CTCHeroAttachableAppearanceModifiers@@AAEXXZ=@HiddenMaterials@4")
#pragma comment(linker, "/alternatename:?UpdateGraphics@CTCHeroAttachableAppearanceModifiers@@AAEXXZ=@Graphics@4")
#pragma comment(linker, "/alternatename:?SetAsChanged@CTCGraphicAppearance@NGraphicAppearance@@QAEXK@Z=@SetChanged@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
int main()
{
    for (int flags = 0; flags < 256; ++flags) for (int has = 0; has < 2; ++has) for (int n = 0; n < 4; ++n) for (int count = 0; count < 2; ++count) {
        bool loaded = (flags & 4) != 0; SetLookup(has != 0, count); At<long*>(g_def[0], 0x54) = g_list; At<long*>(g_def[0], 0x58) = At<long*>(g_def[0], 0x5C) = g_list + n; At<void*>(g_self, 4) = g_thing; g_self[0x14] = (char)flags; At<void*>(g_thing, 0x64) = g_graphic; At<void*>(g_thing, 0x70) = g_base[0];
        char want[200]; want[0] = 0; if (!loaded && has) { for (int i = 0; i < n; ++i) sprintf(want + strlen(want), "add%ld ", g_list[i]); if (!count) strcat(want, "def-gone "); } strcat(want, "add99 modifiers materials graphics changed ");
        Function(g_self); EXPECT(want); LOOKED(loaded ? 0 : 1, count); CHECK((unsigned char)g_self[0x14] == (flags & 0xFE) && At<long>(g_self, 0x10) == 123456);
    }
    printf(g_fails ? "007079e0_TEST FAIL\n" : "007079e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
