// Behaviour test for 0x005C3180: CTCInventoryWeapons::GetActiveProjectileWeaponDamage() -- the damage of the shot of the ranged weapon in use
// No ranged weapon or a dead one gives 0; two damages, other holders of the three definitions or none.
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
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CWeaponDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the wanted definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == 0x777); *result = g_def[1]; ++At<long>(g_def[1], 4); return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")

static char g_seen; static void FillStack() { char stack[600]; memset(stack, 0x11, sizeof stack); g_seen = stack[300]; }            // what the row does not set itself is then no zero
extern "C" float __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?GetActiveProjectileWeaponDamage@CTCInventoryWeapons@@QBEMXZ")
static char g_self[0x160], g_weapon[0xC0]; static bool g_alive, g_none;
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void* __fastcall GetItem(const void* pointer) { CHECK(pointer == g_self + 0x141); return g_none ? 0 : g_weapon; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
int main()
{
    for (int k = 0; k < 64; ++k) {
        g_alive = (k & 1) != 0; g_none = !g_alive && k >= 32; At<char>(g_weapon, 0x91) = !g_alive; int count = k >> 1 & 1, count2 = k >> 2 & 1; float damage = k & 8 ? 12.5f : 90.0f; SetLookup(true, count); At<long>(g_def[1], 4) = count2; bool last = (k & 16) != 0; if (last) At<long>(g_base[0], 4) = 0;            // last: nobody else holds the weapon's own definition
        At<void*>(g_weapon, 0x70) = g_base[0]; At<long>(g_def[0], 0xA0) = 0x777; At<float>(g_def[1], 0x54) = damage;
        FillStack(); CHECK(Function(g_self) == (g_alive ? damage : 0.0f)); char want[60]; sprintf(want, "%s%s%s", g_alive && last ? "base-gone " : "", g_alive && !count2 ? "def2-gone " : "", g_alive && !count ? "def-gone " : ""); EXPECT(want); if (last) { CHECK(At<long>(g_base[0], 4) == 0); At<long>(g_base[0], 4) = 3; } CHECK(At<long>(g_self, 4) == 0); LOOKED(g_alive, count); CHECK(At<long>(g_def[1], 4) == count2);
    }
    printf(g_fails ? "005c3180_TEST FAIL\n" : "005c3180_TEST PASS\n");
    return g_fails ? 1 : 0;
}
