// Behaviour test for 0x007744A0: CTCShop::CTCShop(thing) -- the start values, the stock of the definition, never less than the most that is held, and the last day the shop looked at it
// 0 to 3 kinds of goods with more, less and as much as the most; no shop definition; other holders or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCShop@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCTCShop@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCShop@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCShop@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCShop@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCShop@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCShop@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCShop@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCShop@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCShop@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CShopDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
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

extern "C" void* __fastcall Function(void* self, void* edx, void* thing);
#pragma comment(linker, "/alternatename:@Function@12=??0CTCShop@@QAE@AAVCThing@@@Z")
static char g_self[0x60], g_thing[0xC0], g_world[0x20], g_time[0x18], g_goods[3][0x48]; static float g_stock[3][7];
static long g_number; static bool g_known = true;
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_known ? g_base[0] : 0; if (g_known) ++At<long>(g_base[0], 4); return result; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
extern "C" void* __fastcall MakeBase(void* self, void*, void* thing) { CHECK(self == g_self && thing == g_thing); At<void*>(self, 4) = thing; return self; }
extern "C" void* __fastcall MakePointer(void* pointer) { CHECK(pointer == g_self + 0x10); At<void*>(pointer, 4) = 0; return pointer; }
extern "C" void __fastcall TestDefinition(const void* def) { CHECK(def == g_def[0]); Log("test"); }
extern "C" float* __fastcall AtGoods(void* map, void*, const long* kind) { CHECK(map == g_self + 0x34 && *kind >= 500 && *kind < 503); char b[20]; sprintf(b, "goods%ld", *kind); Log(b); return g_stock[*kind - 500]; }
extern "C" void* __fastcall GetWorld(const void* self) { CHECK(self == g_self); return g_world; }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@MakeBase@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:?Test@CShopDef@@QBEXXZ=@TestDefinition@4")
#pragma comment(linker, "/alternatename:??A?$map@JVCShopItem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCShopItem@@@std@@@3@@std@@QAEAAVCShopItem@@ABJ@Z=@AtGoods@12")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
int main()
{
    At<void*>(g_world, 0x1C) = g_time;
    for (int k = 0; k < 4 * 27 * 8; ++k) {
        int n = k % 4, i, j, c = k / 4 % 27, m = k / 108, count = m >> 1 & 1; bool has = (m & 1) != 0, lastBase = (m & 4) != 0; SetLookup(has, count); if (lastBase) At<long>(g_base[0], 4) = 0; g_number = 0x6000 + k; At<unsigned short>(g_thing, 0x8C) = (unsigned short)g_number; At<long>(g_time, 0x14) = 1000 + k; At<void*>(g_def[0], 0x40) = g_goods[0]; At<void*>(g_def[0], 0x44) = g_goods[0] + n * 0x48;
        float want2[3][7]; memset(g_stock, 0, sizeof g_stock); memset(want2, 0, sizeof want2); char want[100]; strcpy(want, has ? "test " : "");
        for (i = 0; i < 3; ++i) { At<long>(g_goods[i], 0x28) = 500 + i; for (j = 0; j < 7; ++j) At<float>(g_goods[i], 0x2C + 4 * j) = (float)(10 * i + j + 1); At<float>(g_goods[i], 0x2C) = 2.0f + c % 3; At<float>(g_goods[i], 0x34) = 3.0f; if (has && i < n) { memcpy(want2[i], g_goods[i] + 0x2C, 28); if (c % 3 == 0) want2[i][0] = 3.0f; sprintf(want + strlen(want), "goods%d ", 500 + i); } c /= 3; }
        if (has && !count) strcat(want, "def-gone "); if (lastBase) strcat(want, "base-gone "); memset(g_self, 0x5A, sizeof g_self); void* dirt = malloc(0x30); memset(dirt, 0x5A, 0x30); free(dirt); CHECK(Function(g_self, 0, g_thing) == g_self); EXPECT(want); CHECK(!memcmp(want2, g_stock, sizeof want2)); if (lastBase) At<long>(g_base[0], 4) += 3; LOOKED(1, count);
        char after[sizeof g_self]; memset(after, 0x5A, sizeof after); static const char zeros[] = { 0x14, 0x18, 0x1C, 0x20, 0x28, 0x2C, 0x30, 0x38, 0x44, 0x4C, 0x54 }; for (i = 0; i < (int)sizeof zeros; ++i) At<long>(after, zeros[i]) = 0; At<long>(after, 0xC) = 1; At<long>(after, 0x40) = -1; At<long>(after, 0x48) = 970 + k; after[0x50] = 0; At<void*>(after, 4) = g_thing; char* node = At<char*>(g_self, 0x34); At<void*>(after, 0) = At<void*>(g_self, 0); At<void*>(after, 0x10) = At<void*>(g_self, 0x10); At<void*>(after, 0x34) = node;
        CHECK(!memcmp(after, g_self, sizeof after) && node[0] == 0 && At<void*>(node, 4) == 0 && At<char*>(node, 8) == node && At<char*>(node, 0xC) == node && At<void*>(g_self, 0) != 0 && At<void*>(g_self, 0x10) != 0); free(node);
    }
    printf(g_fails ? "007744a0_TEST FAIL\n" : "007744a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
