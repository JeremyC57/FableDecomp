// Behaviour test for 0x0071DA70: CTCHeroMorph::AddTattoo(number) -- a new tattoo takes the place of those it covers, or takes all of them away
// 0 to 3 tattoos before, every pair of body areas from a list, the finer areas, tattoos of the same definition and without one; room in the list or none; other holders or none.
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
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CTattooDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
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

extern "C" void __fastcall Function(void* self, void* edx, long number);
#pragma comment(linker, "/alternatename:@Function@12=?AddTattoo@CTCHeroMorph@@QAEXJ@Z")
static char g_self[0x60], g_world[4];
static long g_number; static bool g_known = true;
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_known ? g_base[0] : 0; if (g_known) ++At<long>(g_base[0], 4); return result; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
extern "C" void* __fastcall PeekWorld(const void* self) { CHECK(self == g_self); Log("changed"); return g_world; }
extern "C" long __fastcall GetFrame() { return 0x5151; }
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
int main()
{
    static const long areas[] = { 0, 1, 8, 9, 24 }, parts[] = { 0, 1, 2, 3 };
    for (int k = 0; k < 15 * 25 * 16; ++k) for (int m = 0; m < 16; ++m) {
        int i, list = k % 15, n = list == 0 ? 0 : list < 3 ? 1 : list < 7 ? 2 : 3, bits = list == 0 ? 0 : list - (1 << n) + 1, a = k / 15 % 5, b = k / 75 % 5, c = k / 375 % 4, d = k / 1500; bool has = (m & 3) != 1, has2 = (m & 3) != 2, all = (m & 7) == 7, room = (m & 8) != 0; int count = m >> 2 & 1; g_known = m != 15; g_number = 0x5000 + k;
        SetLookup(has, count); g_has[1] = has2; long counts[2] = { 0, 3 }; At<char>(g_def[0], 0x3C) = all; At<long>(g_def[0], 0x40) = areas[a]; At<long>(g_def[1], 0x40) = areas[b]; At<long>(g_def[0], 0x48) = parts[c]; At<long>(g_def[1], 0x48) = parts[d];
        void** first = (void**)malloc(20); void* left[5]; int l = 0; long over = areas[a] & areas[b]; bool covers = over && !(over == 8 && !(parts[c] & parts[d]) && parts[c] && parts[d]); char want[120]; want[0] = 0; bool runs = g_known && has;
        for (i = 0; i < n; ++i) { int which = bits >> i & 1; first[i] = g_base[which]; ++counts[which]; bool goes = runs && (all || (which ? has2 && covers : areas[a] != 0)); if (!goes) left[l++] = first[i]; if (runs && !all && which && has2 && !count) strcat(want, "def2-gone "); }
        if (runs && !all) left[l++] = g_base[0]; if (runs) strcat(want, "changed "); long after[2] = { 0, 3 }; for (i = 0; i < l; ++i) ++after[left[i] == g_base[1]]; if (runs && !count) strcat(want, "def-gone "); At<long>(g_base[0], 4) = counts[0]; At<long>(g_base[1], 4) = counts[1]; if (g_known && !after[0]) strcat(want, "base-gone ");
        memset(g_self, 0x5A, sizeof g_self); At<void**>(g_self, 0x1C) = first; At<void**>(g_self, 0x20) = first + n; At<void**>(g_self, 0x24) = first + n + (room ? 1 : 0); Function(g_self, 0, g_number); EXPECT(want); void** now = At<void**>(g_self, 0x1C);
        CHECK(At<void**>(g_self, 0x20) - now == l && (!l || !memcmp(now, left, l * 4)) && At<void**>(g_self, 0x24) >= At<void**>(g_self, 0x20) && g_strings == 0 && At<long>(g_base[0], 4) == after[0] && At<long>(g_base[1], 4) == after[1]); CHECK(g_self[0x3D] == (runs ? 1 : 0x5A) && g_self[0x3C] == 0x5A && g_self[0x3E] == 0x5A && At<long>(g_self, 0x34) == (runs ? 0x5151 : 0x5A5A5A5A)); if (g_fails > 10) return 1;
        free(now);
    }
    printf(g_fails ? "0071da70_TEST FAIL\n" : "0071da70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
