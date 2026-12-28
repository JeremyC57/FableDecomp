// Behaviour test for 0x005D66BA: CTCInventoryStats::SetCreatureAsKilled(creature) -- counts a killed creature under its creature group
// The group is in the table or not; other holders of the two definitions or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$_M_find@K@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBKJ@std@@@1@ABK@Z=_Unused")
#pragma comment(linker, "/alternatename:??A?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAEAAJABK@Z=_Unused")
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

extern "C" void __fastcall Function(void* self, void* edx, void* creature);
#pragma comment(linker, "/alternatename:@Function@12=?SetCreatureAsKilled@CTCInventoryStats@@QAEXPAVCThing@@@Z")
static long g_number; static const bool g_noBase = false; static char g_self[0x150], g_thing[0xC0], g_header[0x20], g_node[0x20]; static bool g_found; static long g_value;
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_noBase ? 0 : g_base[0]; if (!g_noBase) ++At<long>(g_base[0], 4); return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")

extern "C" void* __fastcall GetManager() { return g_manager; }
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetManager@0")

extern "C" void* __fastcall FindGroup(void* tree, void*, const unsigned long* key) { CHECK(tree == g_self + 0x134 && *key == At<unsigned long>(g_def[0], 0xAC)); Log("find"); return g_found ? g_node : g_header; }
extern "C" long* __fastcall AtGroup(void* map, void*, const unsigned long* key) { CHECK(map == g_self + 0x134 && *key == At<unsigned long>(g_def[0], 0xAC)); Log("insert"); g_value = 0; return &g_value; }
namespace std {
template<class A, class B> struct pair; template<class P> struct _Select1st; template<class T> struct less; template<class T> class allocator; template<class V> struct _Rb_tree_node;
template<class K, class V, class S, class C, class A> class _Rb_tree { template<class T> _Rb_tree_node<V>* _M_find(const T&) const; };
template<class K, class V, class C, class A> class map { public: V& operator[](const K&); };
typedef pair<const unsigned long, long> Item; typedef _Rb_tree<unsigned long, Item, _Select1st<Item>, less<unsigned long>, allocator<Item> > Tree;
template<> template<> _Rb_tree_node<Item>* Tree::_M_find<unsigned long>(const unsigned long& key) const { return (_Rb_tree_node<Item>*)FindGroup((void*)this, 0, &key); }
template<> long& map<unsigned long, long, less<unsigned long>, allocator<Item> >::operator[](const unsigned long& key) { return *AtGroup(this, 0, &key); }
}
int main()
{
    for (int k = 0; k < 8; ++k) {
        int count = k & 1; g_found = (k & 2) != 0; bool lastBase = (k & 4) != 0; SetLookup(true, count); if (lastBase) At<long>(g_base[0], 4) = 0; g_number = 0x4321 + k; At<unsigned short>(g_thing, 0x8C) = (unsigned short)g_number; At<unsigned long>(g_def[0], 0xAC) = 0x80000; At<long>(g_thing, 4) = At<long>(g_self, 4) = 7; At<void*>(g_self, 0x134) = g_header; At<long>(g_node, 0x14) = 41; At<long>(g_header, 0x14) = 5; g_value = -1;
        char want[100]; sprintf(want, "find %s%s%s", g_found ? "" : "insert ", count ? "" : "def-gone ", lastBase ? "base-gone " : ""); Function(g_self, 0, g_thing); EXPECT(want); CHECK(At<long>(g_node, 0x14) == (g_found ? 42 : 41) && g_value == (g_found ? -1 : 1) && At<long>(g_header, 0x14) == 5 && At<long>(g_thing, 4) == 7 && At<long>(g_self, 4) == 7); if (lastBase) At<long>(g_base[0], 4) += 3; LOOKED(1, count);
    }
    printf(g_fails ? "005d66ba_TEST FAIL\n" : "005d66ba_TEST PASS\n");
    return g_fails ? 1 : 0;
}
